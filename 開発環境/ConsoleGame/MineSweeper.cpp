#include <iostream>
#include <chrono>
#include <mutex>
#include <random>
#include <thread>
#include <queue>
#include <vector>
#include "winsock_wrapper.h"

#include "BitFlag.h"
#include "KeyStateData.h"
#include "MineSweeperData.h"
#include "TimeData.h"

#include "KeyState.h"
#include "MineSweeper.h"

MineSweeper::MineSweeper()
: mmtRandMT(std::random_device{}())
, mpKeyState(new KeyState())
, mstPreGameOverExplosioTime(TIME_DATA())
, mstDrawPos(2, 6)
, mstGameRule(VECTOR_2(5, 5))
, mstAllCellData()
, mstOneCommunicationData()
, mmtCommunicationDataMutex()
, mmtCommunicationFlagMutex()
, mtrCommunicationDataGetProcessThread()
, meGameState(GAME_STATE::IN_COMMUNICATING)
, meNextGameState(GAME_STATE::IN_COMMUNICATING)
, munBombNumber(0u)
, mbCommunicationFlag(false)
, mbCommunicationEndFlag(false)
, mbHostFlag(true)//false)
, mbGameRuleDecisionFlag(false)
, mbGameLoopFlag(true)
{
	for (int i = 0; i <PLAYER_TYPE::PLAYER_MAX; i++)
	{
		mstPlayerDatas[i] = PLAYER_DATA();
	}

	mstNowTimeData.Time = std::chrono::duration_cast<std::chrono::milliseconds>(
																				std::chrono::steady_clock::now().time_since_epoch()
																				).count();
}
MineSweeper::~MineSweeper()
{
	
}

// 通信開始
void MineSweeper::StartCommunication()
{
	// 通信
	mbHostFlag = Connect(); // 相手と繋がるまで待つ

	// スレッド開始
	{
		// 既に動いている場合は停止
		if (mtrCommunicationDataGetProcessThread.joinable()) {
			mtrCommunicationDataGetProcessThread.join();
		}

		// 通信相手設定
		mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].playerFlag = true;
		mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].selectPos = VECTOR_2();

		// スレッド開始
		mtrCommunicationDataGetProcessThread = std::thread(&MineSweeper::CommunicationDataGetProcess, this);
		mbCommunicationFlag = true;
	}
}

// 初期化
void MineSweeper::Init()
{
	system("cls"); // コンソール画面をクリア

	// ゲーム情報初期化
	{
		mstAllCellData.clear();
		mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectPos = VECTOR_2(0, 0);
		munBombNumber = 0;
		mbGameRuleDecisionFlag = false;
		mstGameRule.preSelectStartPos = VECTOR_2(-1, -1);

		// セルをすべて設定
		AllCellSetting();

		// 通信情報の伝達が終了してから初期化
		std::lock_guard<std::mutex> lock(mmtCommunicationDataMutex);
		mstOneCommunicationData.clear();
	}
}

/// ゲーム処理をするか確認
bool MineSweeper::GameProcessIsConfirmation()
{
	if (PeekMessage(mpKeyState->GetMsg(), NULL, 0, 0, PM_REMOVE))
	{
		// 文字コードに変換する
		TranslateMessage(mpKeyState->GetMsg());
		DispatchMessage(mpKeyState->GetMsg());
		return false;
	}

	uint32_t nowTime = std::chrono::duration_cast<std::chrono::milliseconds>(
																				std::chrono::steady_clock::now().time_since_epoch()
																				).count();

	// 経過時間差分
	uint32_t timeDiff = nowTime - mstNowTimeData.Time;
	if (timeDiff < mulOneFrameTime)
	{
		return false;
	}
	else
	{
		mstNowTimeData += timeDiff;
	}

	return true;
}

// 更新
void MineSweeper::Update()
{
	// キー更新
	mpKeyState->Update();

	// 通信情報取得
	CommunicationReceivedData();

	// ゲームステート更新
	if (meGameState != meNextGameState)
	{
		meGameState = meNextGameState;

		DrawStateChange();
	}

	switch (meGameState)
	{
	case GAME_STATE::IN_COMMUNICATING:
		// 通信をつなげる
		StartCommunication();
		meNextGameState = GAME_STATE::GAME_SETTING;

		Init();
		break;

	case GAME_STATE::GAME_SETTING:
		if (mbGameRuleDecisionFlag)
		{
			break;
		}
		// セルの大きさを決める&初めの開ける場所を決める
		CellSizeAndStartPosSetting();
		break;

	case GAME_STATE::GAME_LOOP:
		// セル選択位置設定
		SetSelectCell();

		// セル処理
		CellProcess();

		break;

	case GAME_STATE::GAME_OVER_EXPLOSION:
		// ゆっくりすべて爆破(飛ばせるようにする)
		if ((mstPreGameOverExplosioTime + 250u) < mstNowTimeData)
		{
			// 爆発設定フラグ
			bool setExplosioFlag = false;
			// 爆発させる
			for (int y = 0; y < mstGameRule.fieldSize.y; y++)
			{
				for (int x = 0; x < mstGameRule.fieldSize.x; x++)
				{
					if (mstAllCellData[y][x].bombFlag && (mstAllCellData[y][x].cellState != CELL_STATE::EXPLOSION))
					{
						mstAllCellData[y][x].cellState = CELL_STATE::EXPLOSION;
						mstAllCellData[y][x].cellDataChangeFlag = true;
						setExplosioFlag = true;
					}
				}

				if (setExplosioFlag)
				{
					break;
				}
			}

			// 爆発設定出来ていなければ爆弾は爆発し切っているからリザルトに移動
			if (!setExplosioFlag)
			{
				SetResult();
			}

			mstPreGameOverExplosioTime = mstNowTimeData;
		}
		break;

	case GAME_STATE::RESULT:
		ResultSelectChange();

		ResultSelectDecision();
		break;
	}
}

// 描画
void MineSweeper::Draw()
{
	if (mpKeyState->GetMineSweeperKey(KEY_MINE_SWEEPER_TYPE::SCREEN_RESET))
	{
		system("cls"); // コンソール画面をクリア
		// 画面描画設定
		DrawStateChange();

		if ((meGameState == GAME_STATE::GAME_SETTING) ||
			(meGameState == GAME_STATE::GAME_LOOP))
		{
			for (int y = 0; y < mstGameRule.fieldSize.y; y++)
			{
				for (int x = 0; mstGameRule.fieldSize.x; x++)
				{
					mstAllCellData[y][x].cellDataChangeFlag = true;
				}
			}
		}
	}

	switch (meGameState)
	{
	case GAME_STATE::IN_COMMUNICATING:
		break;

	case GAME_STATE::GAME_SETTING:

		std::cout << "\x1b[3;5H大きさ: " << mstGameRule.fieldSize.x << "(横)" << mstGameRule.fieldSize.y << "(縦)";
		std::cout << "\x1b[4;5H開始位置: " << mstGameRule.startPos.x << "(横)" << mstGameRule.startPos.y << "(縦)     "
			<< "爆弾の数: " << ((mstGameRule.fieldSize.y * mstGameRule.fieldSize.x) - 9) / 4 << "個";

		DrawAllCell();	// セル描画
		if (mbHostFlag)
		{
			DrawSelectPos(mstGameRule.startPos, mstGameRule.preSelectStartPos, VECTOR_2(-1, -1), VECTOR_2(-1, -1), DRAW_TYPE::MY_DRAW);
		}
		else
		{
			DrawSelectPos(VECTOR_2(-1, -1), VECTOR_2(-1, -1), mstGameRule.startPos, mstGameRule.preSelectStartPos, DRAW_TYPE::COMMUNICATION_DRAW);
		}
		mstGameRule.preSelectStartPos = mstGameRule.startPos;
		break;

	case GAME_STATE::GAME_LOOP:
		DrawAllCell();	// セル描画
		DrawSelectPos(mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectPos, mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].preSelectPos, mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].selectPos, mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].preSelectPos);
		mstPlayerDatas[PLAYER_TYPE::MY_PLAYER           ].preSelectPos = mstPlayerDatas[PLAYER_TYPE::MY_PLAYER           ].selectPos;
		mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].preSelectPos = mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].selectPos;
		break;

	case GAME_STATE::GAME_OVER_EXPLOSION:
		DrawAllCell();	// セル描画
		DrawSelectPos(mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectPos, mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].preSelectPos, mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].selectPos, mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].preSelectPos);
		mstPlayerDatas[PLAYER_TYPE::MY_PLAYER           ].preSelectPos = mstPlayerDatas[PLAYER_TYPE::MY_PLAYER           ].selectPos;
		mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].preSelectPos = mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].selectPos;
		break;

	case GAME_STATE::RESULT:
		DrawAllCell();	// セル描画
		DrawResult();// 選択肢描画
		break;
	}
}

// 終了
void MineSweeper::Finalize()
{
	// キー状態ポインタ削除
	delete mpKeyState;

	// 通信終了
	CommunicationCutting();

	// 終了時の文字がゲーム画面にかぶらないようにする
	std::cout << "\x1b[" << mstGameRule.fieldSize.y + mstDrawPos.y + 1 + 1/*セル内から一つ下の列に移動*/ << ";" << mstGameRule.fieldSize.x + mstDrawPos.x + 1 << "H";
}

// ゲームループするか取得
bool MineSweeper::GetGameLoopFlag()
{
	bool endFlag = true;
	
	if (mpKeyState->GetMsg() != nullptr)
	{
		endFlag &= !(WM_QUIT == mpKeyState->GetMsg()->message);
	}

	// エスケープを押したら終了
	endFlag &= !mpKeyState->GetSpecialKeyDown_Board(KEY_BOARD_SPECIAL::ESC);

	// ゲームループフラグ
	endFlag &= mbGameLoopFlag;

	return endFlag;
}

// 通信情報取得処理
void MineSweeper::CommunicationDataGetProcess()
{
	std::unique_lock<std::mutex> lock(mmtCommunicationFlagMutex);

	while (!mbCommunicationEndFlag)
	{
		lock.unlock();

		// 通信処理
		{
			std::vector<char> communicationCharData = Receive();

			mmtCommunicationDataMutex.lock();
			mstOneCommunicationData.push_back(CommunicationCharDataToCommunicationStructData(communicationCharData));
			mmtCommunicationDataMutex.unlock();
		}

		lock.lock();
	}
}

// 受け取った通信情報を処理する
void MineSweeper::CommunicationReceivedData()
{
	std::lock_guard<std::mutex> lock(mmtCommunicationDataMutex);
	for (ONE_COMMUNICATION_DATA& oneCommunicationData : mstOneCommunicationData)
	{
		switch (oneCommunicationData.communicationDataType)
		{
		case COMMUNICATION_TYPE::CELL_DATA:					// セル情報
		{
			ONE_CELL_DATA* cellData = &mstAllCellData[oneCommunicationData.oneCellData.dataPos.y][oneCommunicationData.oneCellData.dataPos.x];
			// セル状態
			if ((oneCommunicationData.oneCellData.oneGridData.cellState != cellData->cellState) &&
				(oneCommunicationData.oneCellData.oneGridData.cellState == CELL_STATE::OPEN))
			{
				ReduceOpenPossibleCellNumber();
			}
			cellData->cellState = oneCommunicationData.oneCellData.oneGridData.cellState;
			// エスケープシーケンス
			if (oneCommunicationData.oneCellData.oneGridData.escapeSequenceStringIndex < SUSPICION_ESCAPE_SEQUENCE_TYPE::COMMUNICATION_SUSPICION_ESCAPE_SEQUENCE_0)
			{
				cellData->escapeSequenceStringIndex = (oneCommunicationData.oneCellData.oneGridData.escapeSequenceStringIndex + SUSPICION_ESCAPE_SEQUENCE_TYPE::COMMUNICATION_SUSPICION_ESCAPE_SEQUENCE_0);
			}
			else
			{
				cellData->escapeSequenceStringIndex = oneCommunicationData.oneCellData.oneGridData.escapeSequenceStringIndex;
			}
			// 爆弾&描画ナンバーのフラグ
			cellData->bombFlag = oneCommunicationData.oneCellData.oneGridData.bombFlag;
			cellData->drawNumberFlag = oneCommunicationData.oneCellData.oneGridData.drawNumberFlag;
			// 周囲の爆弾数
			cellData->surroundingBombNumber = oneCommunicationData.oneCellData.oneGridData.surroundingBombNumber;
			// 変更フラグ「true」
			cellData->cellDataChangeFlag = true;
		}
			break;

		case COMMUNICATION_TYPE::SELECT_POS:				// 選択座標
			mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].selectPos = oneCommunicationData.selectPos;
			break;

		case COMMUNICATION_TYPE::GAME_RULE:					// ゲームルール
		{
			// フィールドサイズ確認用
			VECTOR_2 preFieldSize = mstGameRule.fieldSize;
			// ゲームフィールドの大きさ
			mstGameRule.fieldSize = oneCommunicationData.gameRule.fieldSize;
			// ゲーム開始座標
			mstGameRule.startPos = oneCommunicationData.gameRule.startPos;
			// 開けれるセルの数
			mstGameRule.openPossibleCellNumber = oneCommunicationData.gameRule.openPossibleCellNumber;

			if (preFieldSize != mstGameRule.fieldSize)
			{
				system("cls"); // コンソール画面をクリア
				DrawStateChange();
				// セルをすべて設定
				AllCellSetting();

				// 範囲外のフィールド削除
				CleanupFieldsAfterResize(preFieldSize, mstGameRule.fieldSize);

				// 選択再描画
				mstGameRule.preSelectStartPos = VECTOR_2(-1, -1);
			}
		}
			break;

		case COMMUNICATION_TYPE::GAME_RULE_DETERMINING:		// ゲームルール決定
			mbGameRuleDecisionFlag = true;
			StartMineSweeper();
			meNextGameState = GAME_STATE::GAME_LOOP;
			break;

		case COMMUNICATION_TYPE::DATA_RECEIVING_COMPLETE:	// データ受け取り完了
			meNextGameState = GAME_STATE::GAME_LOOP;
			break;

		case COMMUNICATION_TYPE::GAME_CLEAR:				// ゲームクリア
			meNextGameState = GAME_STATE::RESULT;
			break;

		case COMMUNICATION_TYPE::GAME_OVER:					// ゲームオーバー
			meNextGameState = GAME_STATE::GAME_OVER_EXPLOSION;
			break;

		case COMMUNICATION_TYPE::DISCONNECT:				// 切断
			mbCommunicationFlag = false;
			CommunicationCutting();
			break;

		case COMMUNICATION_TYPE::SELECTION:					// 選択
			mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].selectNumber = oneCommunicationData.selectNumber;
			break;

		default:
			std::cerr << "エラー: 通信種類がでたらめな通信情報です" << std::endl;
			break;
		}
	}
	mstOneCommunicationData.clear();
}

// 通信相手に情報を送る
void MineSweeper::CommunicationSendData(ONE_COMMUNICATION_DATA& oneCommunicationData)
{
	Send(CommunicationStructDataToCommunicationCharData(oneCommunicationData));
}

// 通信情報　構造体→char
std::vector<char> MineSweeper::CommunicationStructDataToCommunicationCharData(ONE_COMMUNICATION_DATA oneCommunicationData)
{
	std::vector<char> communicationCharData;
	communicationCharData.clear();
	switch (oneCommunicationData.communicationDataType)
	{
	case COMMUNICATION_TYPE::CELL_DATA:					// セル情報
		communicationCharData.reserve(16);// char(1バイト) + CELL_STATE(1バイト) + エスケープシーケンス用(1バイト) + boo*2(2ビット→1バイト) + VECTOR_2(8バイト) + int(4バイト)
		communicationCharData.push_back((char)oneCommunicationData.communicationDataType);
		// セル状態
		communicationCharData.push_back((char)oneCommunicationData.oneCellData.oneGridData.cellState);
		// エスケープシーケンス
		communicationCharData.push_back(oneCommunicationData.oneCellData.oneGridData.escapeSequenceStringIndex);
		// 爆弾&描画ナンバーのフラグ
		communicationCharData.push_back((char)(((oneCommunicationData.oneCellData.oneGridData.bombFlag	     ? 1 : 0) << 0) +
											   ((oneCommunicationData.oneCellData.oneGridData.drawNumberFlag ? 0 : 1) << 1))// 相手は見えてこちらは見ない もしくは　相手が見えずこちらが見える
		);
		// セル座標
		CommunicationSetIntToVectorChar(oneCommunicationData.oneCellData.dataPos.x, &communicationCharData);
		CommunicationSetIntToVectorChar(oneCommunicationData.oneCellData.dataPos.y, &communicationCharData);
		// 周囲の爆弾数
		CommunicationSetIntToVectorChar(oneCommunicationData.oneCellData.oneGridData.surroundingBombNumber, &communicationCharData);
		break;

	case COMMUNICATION_TYPE::SELECT_POS:				// 選択座標
		communicationCharData.reserve(9);// char(1バイト) + VECTOR_2(8バイト)
		communicationCharData.push_back((char)oneCommunicationData.communicationDataType);
		// 選択座標
		CommunicationSetIntToVectorChar(oneCommunicationData.selectPos.x, &communicationCharData);
		CommunicationSetIntToVectorChar(oneCommunicationData.selectPos.y, &communicationCharData);
		break;

	case COMMUNICATION_TYPE::GAME_RULE:					// ゲームルール
		communicationCharData.reserve(21);// char(1バイト) + VECTOR_2(8バイト) + VECTOR_2(8バイト) + int(4バイト)
		communicationCharData.push_back((char)oneCommunicationData.communicationDataType);
		// ゲームフィールドの大きさ
		CommunicationSetIntToVectorChar(oneCommunicationData.gameRule.fieldSize.x, &communicationCharData);
		CommunicationSetIntToVectorChar(oneCommunicationData.gameRule.fieldSize.y, &communicationCharData);
		// ゲーム開始座標
		CommunicationSetIntToVectorChar(oneCommunicationData.gameRule.startPos.x, &communicationCharData);
		CommunicationSetIntToVectorChar(oneCommunicationData.gameRule.startPos.y, &communicationCharData);
		// 開けれるセルの数
		CommunicationSetIntToVectorChar(oneCommunicationData.gameRule.openPossibleCellNumber, &communicationCharData);
		break;

	case COMMUNICATION_TYPE::GAME_RULE_DETERMINING:		// ゲームルール決定
	case COMMUNICATION_TYPE::DATA_RECEIVING_COMPLETE:	// データ受け取り完了
	case COMMUNICATION_TYPE::GAME_CLEAR:				// ゲームクリア
	case COMMUNICATION_TYPE::GAME_OVER:					// ゲームオーバー
	case COMMUNICATION_TYPE::DISCONNECT:				// 切断
		communicationCharData.push_back((char)oneCommunicationData.communicationDataType);// 知らせるだけ
		break;

	case COMMUNICATION_TYPE::SELECTION:					// 選択
		communicationCharData.reserve(5);// char(1バイト) + int(4バイト)
		communicationCharData.push_back((char)oneCommunicationData.communicationDataType);
		// 選択数
		CommunicationSetIntToVectorChar(oneCommunicationData.selectNumber, &communicationCharData);
		break;

	default:
		std::cerr << "エラー: 通信種類がでたらめな通信情報です" << std::endl;
		return communicationCharData;
	}

	return communicationCharData;
}

// 通信情報設定　int→vectorChar
void MineSweeper::CommunicationSetIntToVectorChar(int number, std::vector<char>* vectorChar)
{
	vectorChar->push_back((char)((number >> (8 * 0)) & 0xff));
	vectorChar->push_back((char)((number >> (8 * 1)) & 0xff));
	vectorChar->push_back((char)((number >> (8 * 2)) & 0xff));
	vectorChar->push_back((char)((number >> (8 * 3)) & 0xff));
}

// 通信情報　char→構造体
ONE_COMMUNICATION_DATA MineSweeper::CommunicationCharDataToCommunicationStructData(std::vector<char>& communicationCharData)
{
	ONE_COMMUNICATION_DATA oneCommunicationData = ONE_COMMUNICATION_DATA();

	if (communicationCharData.size() <= 0)
	{
		mbGameLoopFlag = false;
		return oneCommunicationData;
	}

	// 通信種類取得
	{
		oneCommunicationData.communicationDataType = (COMMUNICATION_TYPE)communicationCharData[0];
	}

	switch (oneCommunicationData.communicationDataType)
	{
	case COMMUNICATION_TYPE::CELL_DATA:					// セル情報
		// セル状態
		oneCommunicationData.oneCellData.oneGridData.cellState = (CELL_STATE)communicationCharData[1];
		// エスケープシーケンス
		oneCommunicationData.oneCellData.oneGridData.escapeSequenceStringIndex = communicationCharData[2];
		// 爆弾&描画ナンバーのフラグ
		oneCommunicationData.oneCellData.oneGridData.bombFlag       = ((communicationCharData[3] & 0x1) != 0);
		oneCommunicationData.oneCellData.oneGridData.drawNumberFlag = ((communicationCharData[3] & 0x2) != 0);
		// セル座標
		CommunicationSetVectorCharToInt(&oneCommunicationData.oneCellData.dataPos.x, communicationCharData, 4 + (4 * 0));
		CommunicationSetVectorCharToInt(&oneCommunicationData.oneCellData.dataPos.y, communicationCharData, 4 + (4 * 1));
		// 周囲の爆弾数
		CommunicationSetVectorCharToInt((int*)&oneCommunicationData.oneCellData.oneGridData.surroundingBombNumber, communicationCharData, 4 + (4 * 2));
		break;

	case COMMUNICATION_TYPE::SELECT_POS:				// 選択座標
		// 選択座標
		CommunicationSetVectorCharToInt(&oneCommunicationData.selectPos.x, communicationCharData, 1 + (4 * 0));
		CommunicationSetVectorCharToInt(&oneCommunicationData.selectPos.y, communicationCharData, 1 + (4 * 1));
		break;

	case COMMUNICATION_TYPE::GAME_RULE:					// ゲームルール
		// ゲームフィールドの大きさ
		CommunicationSetVectorCharToInt(&oneCommunicationData.gameRule.fieldSize.x, communicationCharData, 1 + (4 * 0));
		CommunicationSetVectorCharToInt(&oneCommunicationData.gameRule.fieldSize.y, communicationCharData, 1 + (4 * 1));
		// ゲーム開始座標
		CommunicationSetVectorCharToInt(&oneCommunicationData.gameRule.startPos.x, communicationCharData, 1 + (4 * 2));
		CommunicationSetVectorCharToInt(&oneCommunicationData.gameRule.startPos.y, communicationCharData, 1 + (4 * 3));
		// 開けれるセルの数
		CommunicationSetVectorCharToInt(&oneCommunicationData.gameRule.openPossibleCellNumber, communicationCharData, 1 + (4 * 4));
		break;

	case COMMUNICATION_TYPE::GAME_RULE_DETERMINING:		// ゲームルール決定
	case COMMUNICATION_TYPE::DATA_RECEIVING_COMPLETE:	// データ受け取り完了
	case COMMUNICATION_TYPE::GAME_CLEAR:				// ゲームクリア
	case COMMUNICATION_TYPE::GAME_OVER:					// ゲームオーバー
	case COMMUNICATION_TYPE::DISCONNECT:				// 切断
		// 種類以外無し
		break;

	case COMMUNICATION_TYPE::SELECTION:					// 選択
		// 選択数
		CommunicationSetVectorCharToInt(&oneCommunicationData.selectNumber, communicationCharData, 1 + (4 * 0));
		break;

	default:
		std::cerr << "エラー: 通信種類がでたらめな数値です" << std::endl;
		return oneCommunicationData;
	}

	return oneCommunicationData;
}

// 通信情報設定　vectorChar→int
void MineSweeper::CommunicationSetVectorCharToInt(int* number, std::vector<char> vectorChar, int vectorCharIndex)
{
	*number = ((((int)vectorChar[vectorCharIndex + 0]) << (8 * 0)) +
			   (((int)vectorChar[vectorCharIndex + 1]) << (8 * 1)) +
			   (((int)vectorChar[vectorCharIndex + 2]) << (8 * 2)) +
			   (((int)vectorChar[vectorCharIndex + 3]) << (8 * 3))
			  );
}

// 通信切断
void MineSweeper::CommunicationCutting()
{
	// 通信相手に終わると送る
	if (mbCommunicationFlag)
	{
		ONE_COMMUNICATION_DATA oneCommunicationData = ONE_COMMUNICATION_DATA(COMMUNICATION_TYPE::DISCONNECT);
		CommunicationSendData(oneCommunicationData);

		mbCommunicationFlag = false;
	}

	// スレッド終了させる
	mmtCommunicationFlagMutex.lock();
	mbCommunicationEndFlag = true;
	mmtCommunicationFlagMutex.unlock();


	// 相手のスレッド終了用に送る空を送る
	Send(std::vector<char>());

	// スレッド終了待ち
	if (mtrCommunicationDataGetProcessThread.joinable())
	{
		mtrCommunicationDataGetProcessThread.join();
	}

	// 通信終了
	CleanupNetwork();

	// 通信プレイヤー情報削除
	mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].playerFlag = false;
}

// セルのサイズと開始位置を設定
void MineSweeper::CellSizeAndStartPosSetting()
{
	if (!mbHostFlag)
	{
		return;
	}

	if (mpKeyState->GetMineSweeperKey(KEY_MINE_SWEEPER_TYPE::SIZE_CHANGE))
	{
		VECTOR_2 preCellSize = mstGameRule.fieldSize;
		if (ChangeVectorByKey(&mstGameRule.fieldSize, MINE_SWEEPER_MAX, MINE_SWEEPER_MIN))
		{
			// 下・右範囲外確認
			if ((mstGameRule.startPos.y >= mstGameRule.fieldSize.y) ||
				(mstGameRule.startPos.x >= mstGameRule.fieldSize.x))
			{
				mstGameRule.startPos = VECTOR_2(0, 0);
			}

			if (mstGameRule.fieldSize != preCellSize)
			{
				// セルをすべて設定
				AllCellSetting();

				// 範囲外のフィールド削除
				CleanupFieldsAfterResize(preCellSize, mstGameRule.fieldSize);
			}


			ONE_COMMUNICATION_DATA oneCommunicationData = ONE_COMMUNICATION_DATA(mstGameRule);
			CommunicationSendData(oneCommunicationData);
		}
	}
	else
	{
		if (ChangeVectorByKey(&mstGameRule.startPos, mstGameRule.fieldSize))
		{
			ONE_COMMUNICATION_DATA oneCommunicationData = ONE_COMMUNICATION_DATA(mstGameRule);
			CommunicationSendData(oneCommunicationData);
		}
	}

	if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::GAME_START))
	{
		mbGameRuleDecisionFlag = true;
		StartMineSweeper();
	}
}

// 選択セル設定
void MineSweeper::SetSelectCell()
{
	if (ChangeVectorByKey(&mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectPos, mstGameRule.fieldSize))
	{
		ONE_COMMUNICATION_DATA oneCommunicationData = ONE_COMMUNICATION_DATA(mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectPos);
		CommunicationSendData(oneCommunicationData);
	}
}

// キーによってベクトルを変更する
bool MineSweeper::ChangeVectorByKey(VECTOR_2* changeVec, VECTOR_2 max, VECTOR_2 min)
{
	// 上変更
	if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::UP))
	{
		changeVec->y--;
	}
	// 下変更
	if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::DOWN))
	{
		changeVec->y++;
	}
	// 左変更
	if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::LEFT))
	{
		changeVec->x--;
	}
	// 右変更
	if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::RIGHT))
	{
		changeVec->x++;
	}

	// 上下範囲外確認
	if (changeVec->y < min.y)
	{
		changeVec->y = max.y - 1;
	}
	else if (changeVec->y >= max.y)
	{
		changeVec->y = min.y;
	}

	// 左右範囲外確認
	if (changeVec->x < min.x)
	{
		changeVec->x = max.x - 1;
	}
	else if (changeVec->x >= max.x)
	{
		changeVec->x = min.x;
	}

	return mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::MOVE);
}

// 全セルを設定
void MineSweeper::AllCellSetting()
{
	mstAllCellData.clear();
	mstAllCellData.reserve(mstGameRule.fieldSize.y);
	// 範囲外を選択していれば(0,0)を選択する
	if ((mstGameRule.fieldSize.y <= mstGameRule.startPos.y) ||
		(mstGameRule.fieldSize.x <= mstGameRule.startPos.x))
	{
		mstGameRule.startPos = VECTOR_2(0, 0);
	}
	// 爆弾設置個所候補
	std::vector<VECTOR_2> bombInstallationPlaceCandidates;
	bombInstallationPlaceCandidates.reserve(mstGameRule.fieldSize.y * mstGameRule.fieldSize.x);
	for (int y = 0; y < mstGameRule.fieldSize.y; y++)
	{
		std::vector<ONE_CELL_DATA> oneLineCellData;
		oneLineCellData.reserve(mstGameRule.fieldSize.x);
		for (int x = 0; x < mstGameRule.fieldSize.x; x++)
		{
			ONE_CELL_DATA oneCellData = ONE_CELL_DATA();

			// if(選択している場所の周辺ではない)
			if ((abs(y - mstGameRule.startPos.y) > 1) ||
				(abs(x - mstGameRule.startPos.x) > 1))
			{
				// 爆弾設置候補に追加
				bombInstallationPlaceCandidates.push_back(VECTOR_2(x, y));
			}

			oneLineCellData.push_back(oneCellData);
		}
		mstAllCellData.push_back(oneLineCellData);
	}

	// シャッフル
	std::shuffle(bombInstallationPlaceCandidates.begin(), bombInstallationPlaceCandidates.end(), mmtRandMT);

	// 爆弾数制限
	if (munBombNumber > bombInstallationPlaceCandidates.size())
	{
		munBombNumber = bombInstallationPlaceCandidates.size();
	}

	for (int i = 0; i < munBombNumber; i++)
	{
		// 爆弾設置
		VECTOR_2 bombPos = bombInstallationPlaceCandidates[i];
		mstAllCellData[bombPos.y][bombPos.x].bombFlag = true;
		
		// 周囲の爆弾数増やす
		for (int j = 0; j < 8; j++)
		{
			VECTOR_2 addSurroundingBombNumberPos = bombPos + GRID_NEIGHBOR_OFFSETS_POSS[j];
			if (IsOutMineSweeperField(addSurroundingBombNumberPos))
			{
				// フィールド外
				continue;
			}

			mstAllCellData[addSurroundingBombNumberPos.y][addSurroundingBombNumberPos.x].surroundingBombNumber++;
		}
	}

	// カウント
	mstGameRule.openPossibleCellNumber = 0;
	std::uniform_int_distribution<int> dist(0, 1);
	for (int y = 0; y < mstGameRule.fieldSize.y; y++)
	{
		for (int x = 0; x < mstGameRule.fieldSize.x; x++)
		{
			// 開けれる
			if (!mstAllCellData[y][x].bombFlag)
			{
				mstGameRule.openPossibleCellNumber++;
			}

			if (dist(mmtRandMT) == 0)
			{
				mstAllCellData[y][x].drawNumberFlag = false;
			}
		}
	}

	if (mbHostFlag)
	{
		ONE_COMMUNICATION_DATA oneCommunicationData = ONE_COMMUNICATION_DATA(mstGameRule);
		CommunicationSendData(oneCommunicationData);
	}
}

// マインスイーパー開始
void MineSweeper::StartMineSweeper()
{
	// セルの数によって爆弾の数を変更する
	munBombNumber = ((mstGameRule.fieldSize.y * mstGameRule.fieldSize.x) - 9) / 4;

	// セルをすべて渡す
	if (mbHostFlag)
	{
		// セルをすべて設定
		AllCellSetting();

		ONE_COMMUNICATION_DATA oneCommunicationData;

		// 全セルを送る
		for (int y = 0; y < mstGameRule.fieldSize.y; y++)
		{
			for (int x = 0; x < mstGameRule.fieldSize.x; x++)
			{
				oneCommunicationData = ONE_COMMUNICATION_DATA(mstAllCellData[y][x], VECTOR_2(x, y));
				CommunicationSendData(oneCommunicationData);
			}
		}

		// 選択しているセルを開ける
		CellOpen(mstGameRule.startPos);

		// ゲームルール決定を送る
		oneCommunicationData = ONE_COMMUNICATION_DATA(COMMUNICATION_TYPE::GAME_RULE_DETERMINING);
		CommunicationSendData(oneCommunicationData);
	}
	else
	{
		// ゲーム開始時情報取得したと送る
		ONE_COMMUNICATION_DATA oneCommunicationData = ONE_COMMUNICATION_DATA(COMMUNICATION_TYPE::DATA_RECEIVING_COMPLETE);
		CommunicationSendData(oneCommunicationData);
	}

	// 選択座標を開始位置に設定
	mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectPos = mstGameRule.startPos;
	ONE_COMMUNICATION_DATA oneCommunicationData = ONE_COMMUNICATION_DATA(mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectPos);
	CommunicationSendData(oneCommunicationData);
}

// セル処理
void MineSweeper::CellProcess()
{
	CELL_PROCESS_TYPE processNumber = CELL_PROCESS_TYPE::NONE;

	// 優先度順に処理をするかを判定
	if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::FLAG))
	{
		processNumber = CELL_PROCESS_TYPE::FLAG_INSTALLATION;
	}
	else if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::OPEN))
	{
		processNumber = CELL_PROCESS_TYPE::OPEN;
	}
	else if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::SUSPICION))
	{
		unsigned short suspicionKeyBit = mpKeyState->GetMineSweeperAllDownKeyFlags().GetNumber(0x3ff, KEY_MINE_SWEEPER_TYPE::SUSPICION_1);
		if ((suspicionKeyBit & 0x001) != 0)
		{
			processNumber = CELL_PROCESS_TYPE::SUSPICION_1;
		}
		else if ((suspicionKeyBit & 0x002) != 0)
		{
			processNumber = CELL_PROCESS_TYPE::SUSPICION_2;
		}
		else if ((suspicionKeyBit & 0x004) != 0)
		{
			processNumber = CELL_PROCESS_TYPE::SUSPICION_3;
		}
		else if ((suspicionKeyBit & 0x008) != 0)
		{
			processNumber = CELL_PROCESS_TYPE::SUSPICION_4;
		}
		else if ((suspicionKeyBit & 0x010) != 0)
		{
			processNumber = CELL_PROCESS_TYPE::SUSPICION_5;
		}
		else if ((suspicionKeyBit & 0x020) != 0)
		{
			processNumber = CELL_PROCESS_TYPE::SUSPICION_6;
		}
		else if ((suspicionKeyBit & 0x040) != 0)
		{
			processNumber = CELL_PROCESS_TYPE::SUSPICION_7;
		}
		else if ((suspicionKeyBit & 0x080) != 0)
		{
			processNumber = CELL_PROCESS_TYPE::SUSPICION_8;
		}
		else if ((suspicionKeyBit & 0x100) != 0)
		{
			processNumber = CELL_PROCESS_TYPE::SUSPICION_9;
		}
		else if ((suspicionKeyBit & 0x200) != 0)
		{
			processNumber = CELL_PROCESS_TYPE::SUSPICION_0;
		}
	}


	// 処理をする
	switch (processNumber)
	{
	case CELL_PROCESS_TYPE::OPEN:
		if (GetSelectCellData()->cellState == CELL_STATE::FLAG_INSTALLATION)
		{
			break;
		}

		// 開けてあり周囲の旗が周囲の爆弾の数と同じならは対外開ける
		if (GetSelectCellData()->cellState == CELL_STATE::OPEN)
		{
			int flagCount = 0;
			for (int i = 0; i < 8; i++)
			{
				VECTOR_2 checkPos = mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectPos + GRID_NEIGHBOR_OFFSETS_POSS[i];
				if (IsOutMineSweeperField(checkPos))
				{
					continue;
				}
				if (mstAllCellData[checkPos.y][checkPos.x].cellState == CELL_STATE::FLAG_INSTALLATION)
				{
					flagCount++;
				}
			}
			if (flagCount != GetSelectCellData()->surroundingBombNumber)
			{
				break;
			}
			for (int i = 0; i < 8; i++)
			{
				VECTOR_2 checkPos = mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectPos + GRID_NEIGHBOR_OFFSETS_POSS[i];
				if (IsOutMineSweeperField(checkPos))
				{
					continue;
				}
				if (mstAllCellData[checkPos.y][checkPos.x].cellState == CELL_STATE::CLOSE)
				{
					// セルを開ける
					CellOpen(checkPos);
				}
			}
			break;
		}
		// 選択しているセルを開く
		CellOpen(mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectPos);
		break;

	case CELL_PROCESS_TYPE::FLAG_INSTALLATION:
		if ((GetSelectCellData()->cellState != CELL_STATE::CLOSE) &&
			(GetSelectCellData()->cellState != CELL_STATE::FLAG_INSTALLATION))
		{
			break;
		}

		// 旗を設置|除外
		if (GetSelectCellData()->cellState == CELL_STATE::FLAG_INSTALLATION)
		{
			GetSelectCellData()->cellState = CELL_STATE::CLOSE;
		}
		else
		{
			GetSelectCellData()->cellState = CELL_STATE::FLAG_INSTALLATION;
		}

		GetSelectCellData()->cellDataChangeFlag = true;

		{
			// 相手に送信
			ONE_COMMUNICATION_DATA oneCommunicationData = ONE_COMMUNICATION_DATA(*GetSelectCellData(), mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectPos);
			CommunicationSendData(oneCommunicationData);
		}
		break;

	case CELL_PROCESS_TYPE::NONE:
		// 何もしない
		break;

	default:// エスケープシーケンス用
		GetSelectCellData()->escapeSequenceStringIndex = ((char)processNumber - (char)CELL_PROCESS_TYPE::SUSPICION_1);
		GetSelectCellData()->cellDataChangeFlag = true;


		{
			// 相手に送信
			ONE_COMMUNICATION_DATA oneCommunicationData = ONE_COMMUNICATION_DATA(*GetSelectCellData(), mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectPos);
			CommunicationSendData(oneCommunicationData);
		}
		break;
	}
}

// セルを開ける
void MineSweeper::CellOpen(VECTOR_2 openCellPos)
{
	mstAllCellData[openCellPos.y][openCellPos.x].cellDataChangeFlag = true;
	// セルが爆弾なら爆発させる
	if (mstAllCellData[openCellPos.y][openCellPos.x].bombFlag)
	{
		mstAllCellData[openCellPos.y][openCellPos.x].cellState = CELL_STATE::EXPLOSION;
		meNextGameState = GAME_STATE::GAME_OVER_EXPLOSION;

		ONE_COMMUNICATION_DATA oneCommunicationData = ONE_COMMUNICATION_DATA(COMMUNICATION_TYPE::GAME_OVER);
		CommunicationSendData(oneCommunicationData);
		return;
	}

	std::queue<VECTOR_2> nextCheckCell;
	
	// 選択セル(セル情報変更フラグは外で有効化)
	// TODO_:色をなくす
	mstAllCellData[openCellPos.y][openCellPos.x].cellState = CELL_STATE::OPEN;
	ReduceOpenPossibleCellNumber();
	ONE_COMMUNICATION_DATA oneCommunicationData = ONE_COMMUNICATION_DATA(mstAllCellData[openCellPos.y][openCellPos.x], openCellPos);
	CommunicationSendData(oneCommunicationData);
	if (mstAllCellData[openCellPos.y][openCellPos.x].surroundingBombNumber == 0)
	{
		nextCheckCell.push(openCellPos);
	}

	while (!nextCheckCell.empty())
	{
		VECTOR_2 checkPos = nextCheckCell.front();
		nextCheckCell.pop();

		for (int i = 0; i < 8; i++)
		{
			VECTOR_2 checkCellPos = checkPos + GRID_NEIGHBOR_OFFSETS_POSS[i];

			if (IsOutMineSweeperField(checkCellPos) || // マインスイーパーのフィールドから、はみ出てないかを確認
				(mstAllCellData[checkCellPos.y][checkCellPos.x].cellState == CELL_STATE::OPEN) || // セルが空いているかを確認
				(mstAllCellData[checkCellPos.y][checkCellPos.x].cellState == CELL_STATE::FLAG_INSTALLATION) // セルに旗がたてられているか確認
				)
			{
				continue;
			}

			mstAllCellData[checkCellPos.y][checkCellPos.x].cellState = CELL_STATE::OPEN;
			ReduceOpenPossibleCellNumber();
			mstAllCellData[checkCellPos.y][checkCellPos.x].cellDataChangeFlag = true;
			oneCommunicationData = ONE_COMMUNICATION_DATA(mstAllCellData[checkCellPos.y][checkCellPos.x], checkCellPos);
			CommunicationSendData(oneCommunicationData);
			if (mstAllCellData[checkCellPos.y][checkCellPos.x].surroundingBombNumber == 0)
			{
				nextCheckCell.push(checkCellPos);
			}
		}
	}
}

// 開ける事が可能なセルの数を減らす
void MineSweeper::ReduceOpenPossibleCellNumber()
{
	mstGameRule.openPossibleCellNumber--;
	if (mstGameRule.openPossibleCellNumber == 0)
	{
		ONE_COMMUNICATION_DATA oneCommunicationData = ONE_COMMUNICATION_DATA(COMMUNICATION_TYPE::GAME_CLEAR);
		CommunicationSendData(oneCommunicationData);
		SetResult();
	}
}

// リザルト設定
void MineSweeper::SetResult()
{
	meNextGameState = GAME_STATE::RESULT;
	mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectNumber = 0;

	system("cls"); // コンソール画面をクリア
	std::cout << "\x1b[1;1H";

	if (mstGameRule.openPossibleCellNumber == 0)
	{
		std::cout << "クリア";
	}
	else
	{
		std::cout << "ゲームオーバー";
	}
	
	std::cout << "\x1b[2;1H";
	std::cout << "どうする?";
	std::cout << "\x1b[3;1H";
	std::cout << " \x1b[92;5;0m>\x1b[0mもう一度遊ぶ   終了   違う人と遊ぶ";//  一人で遊ぶ";
	

	for (int y = 0; y < mstGameRule.fieldSize.y; y++)
	{
		for (int x = 0; x < mstGameRule.fieldSize.x; x++)
		{
			mstAllCellData[y][x].cellDataChangeFlag = true;
		}
	}
}

// リザルト選択変更
void MineSweeper::ResultSelectChange()
{
	// 左変更
	if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::LEFT))
	{
		mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectNumber--;
	}
	// 右変更
	if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::RIGHT))
	{
		mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectNumber++;
	}

	if (mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectNumber < 0)
	{
		mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectNumber = 2;//3;
	}
	else if (mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectNumber >= 3)//4)
	{
		mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectNumber = 0;
	}

	if (mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].preSelectNumber != mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectNumber)
	{
		// 選択を更新
		ONE_COMMUNICATION_DATA oneCommunicationData = ONE_COMMUNICATION_DATA(mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectNumber);
		CommunicationSendData(oneCommunicationData);
	}
}

// リザルト選択決定
void MineSweeper::ResultSelectDecision()
{
	if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::DECISION))
	{
		switch (mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectNumber)
		{
		case 0:// 続行
			// TODO_:通信相手も同じか確認用にワンクッション置けるようにする
			Init();
			meNextGameState = GAME_STATE::GAME_SETTING;
			break;

		case 1:// 終了
			// 終了するため通信切断は終了処理でやる
			mbGameLoopFlag = false;
			break;

		case 2:// 別の人と通信をつなぐ
			CommunicationCutting();// 通信切断
			meNextGameState = GAME_STATE::IN_COMMUNICATING;
			break;

		case 3:// 一人で遊ぶ
			// TODO_:一人ゲームフラグを作成した後に
			//CommunicationCutting();// 通信切断
			//Init();
			//meNextGameState = GAME_STATE::GAME_SETTING;
			break;
		}
	}
}

// リザルト描画
void MineSweeper::DrawResult()
{
	if ((mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].preSelectNumber == mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectNumber) &&
		(mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].preSelectNumber == mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].selectNumber))
	{
		return;
	}
	mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].preSelectNumber = mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectNumber;
	mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].preSelectNumber = mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].selectNumber;
	
	std::cout << "\x1b[3;1H";
	static std::string resultSelectString[3] = { "もう一度遊ぶ", "終了", "違う人と遊ぶ"/*, "一人で遊ぶ"*/ };
	for (int i = 0; i < 3; i++)
	{
		if (i == mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectNumber)
		{
			std::cout << " \x1b[38;5;196m>\x1b[0m";
		}
		else
		{
			std::cout << "  ";
		}

		std::cout << resultSelectString[i];

		if (i == mstPlayerDatas[PLAYER_TYPE::COMMUNICATION_PLAYER].selectNumber)
		{
			std::cout << "\x1b[38;5;195m<\x1b[0m";
		}
		else
		{
			std::cout << " ";
		}
	}
}

// 状態変化時描画
void MineSweeper::DrawStateChange()
{
	std::cout << "\x1b[1;1H";
	switch (meGameState)
	{
	case GAME_STATE::IN_COMMUNICATING:
		break;

	case GAME_STATE::GAME_SETTING:
		std::cout << "//--------------------------------------------------------//\n";
		std::cout << "//盤の大きさと開始位置を設定  操作:WASD,WASD+ALT,Q&P(開始)//\n";
		std::cout << "//                                                        //\n";
		std::cout << "//                                                        //\n";
		std::cout << "//--------------------------------------------------------//\n";

		std::cout << "\x1b[3;5H大きさ: " << mstGameRule.fieldSize.x << "(横)" << mstGameRule.fieldSize.y << "(縦)";
		std::cout << "\x1b[4;5H開始位置: " << mstGameRule.startPos.x << "(横)" << mstGameRule.startPos.y << "(縦)     "
				  << "爆弾の数: " << ((mstGameRule.fieldSize.y * mstGameRule.fieldSize.x) - 9) / 4 << "個";
		break;

	case GAME_STATE::GAME_LOOP:
		std::cout << "//--------------------------------------------------------//\n";
		std::cout << "//                        ゲーム中                        //\n";
		std::cout << "//           操作:WASD,1～9,F(旗設置),H(開ける)           //\n";
		std::cout << "//                                                        //\n";
		std::cout << "//--------------------------------------------------------//\n";
		std::cout  << "\x1b[4;5H爆弾の数: " << munBombNumber << "個";


		for (int y = 0; y < mstGameRule.fieldSize.y; y++)
		{
			std::cout << "\x1b[" << 7 + y << ";1H" << y + 1;
		}

		for (int x = 0; x < mstGameRule.fieldSize.x; x++)
		{
			std::cout << "\x1b[6;" << 4 + (x * 3) << "H" << x + 1;
		}
		break;

	case GAME_STATE::GAME_OVER_EXPLOSION:
		std::cout << "//--------------------------------------------------------//\n";
		std::cout << "//                     ゲームオーバー                     //\n";
		std::cout << "//                    爆弾を踏みました                    //\n";
		std::cout << "//                    すべて爆発します                    //\n";
		std::cout << "//--------------------------------------------------------//\n";
		break;

	case GAME_STATE::RESULT:
		for (int y = 0; y < mstGameRule.fieldSize.y; y++)
		{
			std::cout << "\x1b[" << 7 + y << ";1H" << y + 1;
		}

		for (int x = 0; x < mstGameRule.fieldSize.x; x++)
		{
			std::cout << "\x1b[6;" << 4 + (x * 3) << "H" << x + 1;
		}
		break;
	}
}

// 全セル描画
void MineSweeper::DrawAllCell()
{
	for (int y = 0; y < mstAllCellData.size(); y++)
	{
		for (int x = 0; x < mstAllCellData[y].size(); x++)
		{
			DrawOneCell(VECTOR_2(x, y), &mstAllCellData[y][x]);
		}
	}
}

// 一セル描画
void MineSweeper::DrawOneCell(VECTOR_2 pos, ONE_CELL_DATA* sellData)
{
	if (!sellData->cellDataChangeFlag && (sellData->cellState != CELL_STATE::EXPLOSION))
	{
		return;
	}

	SetDrawPos_MineSweeperField(pos);

	std::cout << SUSPICION_ESCAPE_SEQUENCE[sellData->escapeSequenceStringIndex];

	switch (sellData->cellState)
	{
	case CELL_STATE::OPEN:
		if (meNextGameState == GAME_STATE::RESULT)
		{
			if (sellData->surroundingBombNumber == 0)
			{
				std::cout << "■";
			}
			else
			{
				std::cout << NUMBER_ESCAPE_SEQUENCE[sellData->surroundingBombNumber - 1] << sellData->surroundingBombNumber;
			}
			break;
		}

		if (sellData->surroundingBombNumber == 0)
		{
			std::cout << "■";
		}
		else if (sellData->drawNumberFlag)
		{
			std::cout << NUMBER_ESCAPE_SEQUENCE[sellData->surroundingBombNumber - 1] << sellData->surroundingBombNumber;
		}
		else
		{
			std::cout << "?";
		}
		break;

	case CELL_STATE::CLOSE:
		std::cout << "□";
		break;

	case CELL_STATE::FLAG_INSTALLATION:
		std::cout << "×";
		break;

	case CELL_STATE::EXPLOSION:
		if (((sellData->preExplosionDesignTime + 250u) <= mstNowTimeData) || sellData->cellDataChangeFlag)
		{
			std::cout << EXPLOSION_DESIGN[sellData->explosionDesignNumber];
			sellData->explosionDesignNumber = (sellData->explosionDesignNumber + 1) % EXPLOSION_DESIGN_MAX;
			sellData->preExplosionDesignTime = mstNowTimeData;
		}
		break;
	}
	std::cout << "\x1b[0m";

	sellData->cellDataChangeFlag = false;
}

// フィールドサイズ変更時に範囲外となったフィールドの描画を削除する
void MineSweeper::CleanupFieldsAfterResize(VECTOR_2 preFieldSize, VECTOR_2 fieldSize)
{
	if (fieldSize.x < preFieldSize.x)
	{
		for (int y = 0; y < preFieldSize.y; y++)
		{
			for (int x = (preFieldSize.x - 1); x >= fieldSize.x; x--)
			{
				SetDrawPos_MineSweeperField(x, y);
				std::cout << ' ';
			}
		}
	}

	if (fieldSize.y < preFieldSize.y)
	{
		for (int y = (preFieldSize.y - 1); y >= fieldSize.y; y--)
		{
			for (int x = 0; x < preFieldSize.x; x++)
			{
				SetDrawPos_MineSweeperField(x, y);
				std::cout << ' ';
			}
		}
	}
}

// 選択ポジション描画
void MineSweeper::DrawSelectPos(VECTOR_2 mySelectPos, VECTOR_2 preMySelectPos, VECTOR_2 communicationSelectPos, VECTOR_2 preCommunicationSelectPos, DRAW_TYPE drawType)
{
	// 前回の選択削除
	{
		// 自分の選択
		if ((drawType != DRAW_TYPE::COMMUNICATION_DRAW) && (preMySelectPos != mySelectPos) && (preMySelectPos != -1) &&
				((drawType == DRAW_TYPE::MY_DRAW) || (preMySelectPos != communicationSelectPos))
			)
		{
			std::cout << "\x1b[" << preMySelectPos.y + mstDrawPos.y + 1 << ";" << (preMySelectPos.x * 3) + mstDrawPos.x + 1 << "H";
			std::cout << " ";
			std::cout << "\x1b[" << preMySelectPos.y + mstDrawPos.y + 1 << ";" << (preMySelectPos.x * 3) + mstDrawPos.x + 1 + 2 << "H";
			std::cout << " ";
		}

		// 相手の選択
		if ((drawType != DRAW_TYPE::MY_DRAW)  && (preCommunicationSelectPos != communicationSelectPos) && (communicationSelectPos != -1) &&
				((drawType == DRAW_TYPE::COMMUNICATION_DRAW) ||	(preCommunicationSelectPos != mySelectPos))
			)
		{
			std::cout << "\x1b[" << preCommunicationSelectPos.y + mstDrawPos.y + 1 << ";" << (preCommunicationSelectPos.x * 3) + mstDrawPos.x + 1 << "H";
			std::cout << " ";
			std::cout << "\x1b[" << preCommunicationSelectPos.y + mstDrawPos.y + 1 << ";" << (preCommunicationSelectPos.x * 3) + mstDrawPos.x + 1 + 2 << "H";
			std::cout << " ";
		}
	}

	// 今回の選択描画
	{
		// 自分の選択
		if ((drawType != DRAW_TYPE::COMMUNICATION_DRAW) &&
				((preMySelectPos != mySelectPos) ||// 前回と違う
					((mySelectPos == preCommunicationSelectPos) && (communicationSelectPos != preCommunicationSelectPos))// 一つ前相手と選択肢が同じだった
				)
			)
		{
			std::cout << "\x1b[38;5;196m";
			if ((mySelectPos != communicationSelectPos) || (drawType == DRAW_TYPE::MY_DRAW))
			{
				std::cout << "\x1b[" << mySelectPos.y + mstDrawPos.y + 1 << ";" << (mySelectPos.x * 3) + mstDrawPos.x + 1 << "H";
				std::cout << "[";
				std::cout << "\x1b[" << mySelectPos.y + mstDrawPos.y + 1 << ";" << (mySelectPos.x * 3) + mstDrawPos.x + 1 + 2 << "H";
				std::cout << "]";
			}
			else
			{
				std::cout << "\x1b[" << mySelectPos.y + mstDrawPos.y + 1 << ";" << (mySelectPos.x * 3) + mstDrawPos.x + 1 << "H";
				std::cout << "[";
			}
		}

		// 相手の選択
		if ((drawType != DRAW_TYPE::MY_DRAW) &&
				((preCommunicationSelectPos != communicationSelectPos) ||// 前回と違う
					((communicationSelectPos == preMySelectPos) && (mySelectPos != preMySelectPos))// 一つ前自分と選択肢が同じだった
				)
			)
		{
			std::cout << "\x1b[38;5;195m";
			if ((mySelectPos != communicationSelectPos) || (drawType == DRAW_TYPE::COMMUNICATION_DRAW))
			{
				std::cout << "\x1b[" << communicationSelectPos.y + mstDrawPos.y + 1 << ";" << (communicationSelectPos.x * 3) + mstDrawPos.x + 1 << "H";
				std::cout << "[";
				std::cout << "\x1b[" << communicationSelectPos.y + mstDrawPos.y + 1 << ";" << (communicationSelectPos.x * 3) + mstDrawPos.x + 1 + 2 << "H";
				std::cout << "]";
			}
			else
			{
				std::cout << "\x1b[" << communicationSelectPos.y + mstDrawPos.y + 1 << ";" << (communicationSelectPos.x * 3) + mstDrawPos.x + 1 + 2 << "H";
				std::cout << "]";
			}
		}
	}

	std::cout << "\x1b[0m";
}

// 描画ポジション設定 マインスイーパーフィールド
void MineSweeper::SetDrawPos_MineSweeperField(VECTOR_2 pos) const
{
	std::cout << "\x1b[" << pos.y + mstDrawPos.y + 1 << ";" << (pos.x * 3) + mstDrawPos.x + 1 + 1 << "H";
}

// 描画ポジション設定 マインスイーパーフィールド
void MineSweeper::SetDrawPos_MineSweeperField(int x, int y) const
{
	std::cout << "\x1b[" << y + mstDrawPos.y + 1 << ";" << (x * 3) + mstDrawPos.x + 1 + 1 << "H";
}

// マインスイーパーのフィールド外か調べる
bool MineSweeper::IsOutMineSweeperField(VECTOR_2 pos) const
{
	if ((pos.y < 0) || (mstGameRule.fieldSize.y <= pos.y) || // 縦から、はみ出てないかを確認
		(pos.x < 0) || (mstGameRule.fieldSize.x <= pos.x))   // 横から、はみ出てないかを確認
	{
		return true;
	}

	return false;
}