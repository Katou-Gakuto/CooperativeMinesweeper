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
, mstDrawPos(5, 5)
, mstSelectPos(0, 0)
, mstCellMax(0, 0)
, mstAllCellData()
, mstCommunicationOneCellData()
, mmtCommunicationDataMutex()
, mmtCommunicationFlagMutex()
, mtrCommunicationDataGetProcessThread()
, meGameState(GAME_STATE::IN_COMMUNICATING)
, munBombNumber(0u)
, mbCommunicationFlag(false)
, mbCommunicationEndFlag(false)
, mbHostFlag(false)
, mbGameLoopFlag(true)
{
	mstNowTimeData.Time = std::chrono::duration_cast<std::chrono::milliseconds>(
																				std::chrono::steady_clock::now().time_since_epoch()
																				).count();
	Init();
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
		// スレッド開始
		mtrCommunicationDataGetProcessThread = std::thread(&MineSweeper::CommunicationDataGetProcess, this);
	}
}

// 初期化
void MineSweeper::Init()
{
	system("cls"); // コンソール画面をクリア

	// ゲーム情報初期化
	{
		mstAllCellData.clear();
		mstSelectPos = VECTOR_2(0, 0);
		munBombNumber = 0;

		{// デバッグ
			StartMineSweeper();
		}

		// 通信情報の伝達が終了してから初期化
		std::lock_guard<std::mutex> lock(mmtCommunicationDataMutex);
		mstCommunicationOneCellData.clear();
		mbCommunicationFlag = false;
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
	mpKeyState->Update();

	{ // デバック
		// セル選択位置設定
		SetSelectCell();

		// セル処理
		CellProcess();
	}

	switch (meGameState)
	{
	case GAME_STATE::IN_COMMUNICATING:
		// インターネットの初期設定(ホスト|ゲスト　部屋番号(IPアドレス)決定)

		// インターネットが繋がるまで待つ
		break;

	case GAME_STATE::GAME_SETTING:
		// セルの大きさを決める&初めの開ける場所を決める
		break;

	case GAME_STATE::GAME_LOOP:
		// セル選択位置設定
		SetSelectCell();

		// セル処理
		CellProcess();

		// セル変更時相手にセルの情報を送る

		break;

	case GAME_STATE::GAME_OVER_EXPLOSION:
		// ゆっくりすべて爆破(飛ばせるようにする)
		break;

	case GAME_STATE::RESULT:
		// リザルト描画(続けるか、終了するか、別の人とやるかを選ぶ)
		break;
	}
}

// 描画
void MineSweeper::Draw()
{
	if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::SCREEN_RESET))
	{
		system("cls"); // コンソール画面をクリア
		// 画面描画設定
		// TODO_:
		switch (meGameState)
		{
		}
	}

	{ // デバック
		DrawAllCell();	// セル描画
	}

	switch (meGameState)
	{
	case GAME_STATE::IN_COMMUNICATING:
		break;

	case GAME_STATE::GAME_SETTING:
		DrawAllCell();	// セル描画
		break;

	case GAME_STATE::GAME_LOOP:
		DrawAllCell();	// セル描画
		break;

	case GAME_STATE::GAME_OVER_EXPLOSION:
		DrawAllCell();	// セル描画
		break;

	case GAME_STATE::RESULT:
		break;
	}
}

// 終了
void MineSweeper::Finalize()
{
	// スレッド終了させる
	mmtCommunicationFlagMutex.lock();
	mbCommunicationEndFlag = true;
	mmtCommunicationFlagMutex.unlock();

	// キー状態ポインタ削除
	delete mpKeyState;

	// スレッド終了待ち
	if (mtrCommunicationDataGetProcessThread.joinable())
	{
		mtrCommunicationDataGetProcessThread.join();
	}

	// 通信終了
	CleanupNetwork();

	// 終了時の文字がゲーム画面にかぶらないようにする
	std::cout << "\x1b[" << mstCellMax.y + mstDrawPos.y + 1 + 1/*セル内から一つ下の列に移動*/ << ";" << mstCellMax.x + mstDrawPos.x + 1 << "H";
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
	mmtCommunicationFlagMutex.lock();

	while (!mbCommunicationEndFlag)
	{
		mmtCommunicationFlagMutex.unlock();

		// 通信処理
		{
			mmtCommunicationDataMutex.lock();

			// 通信情報取得
			// TODO_:
			{
			}

			mmtCommunicationDataMutex.unlock();
		}

		mmtCommunicationFlagMutex.lock();
	}

	mmtCommunicationFlagMutex.unlock();
}

// 選択セル設定
void MineSweeper::SetSelectCell()
{
	// 上変更
	if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::UP))
	{
		mstSelectPos.y--;
	}
	// 下変更
	if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::DOWN))
	{
		mstSelectPos.y++;
	}
	// 左変更
	if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::LEFT))
	{
		mstSelectPos.x--;
	}
	// 右変更
	if (mpKeyState->GetMineSweeperKeyDown(KEY_MINE_SWEEPER_TYPE::RIGHT))
	{
		mstSelectPos.x++;
	}

	// 上下範囲外確認
	if (mstSelectPos.y < 0)
	{
		mstSelectPos.y = mstCellMax.y - 1;
	}
	else if (mstSelectPos.y >= mstCellMax.y)
	{
		mstSelectPos.y = 0;
	}

	// 左右範囲外確認
	if (mstSelectPos.x < 0)
	{
		mstSelectPos.x = mstCellMax.x - 1;
	}
	else if (mstSelectPos.x >= mstCellMax.x)
	{
		mstSelectPos.x = 0;
	}
}

// 全セルを設定
void MineSweeper::AllCellSetting()
{
	mstAllCellData.clear();
	mstAllCellData.reserve(mstCellMax.y);
	// 範囲外を選択していれば(0,0)を選択する
	if ((mstCellMax.y <= mstSelectPos.y) ||
		(mstCellMax.x <= mstSelectPos.x))
	{
		mstSelectPos = VECTOR_2(0, 0);
	}
	// 爆弾設置個所候補
	std::vector<VECTOR_2> bombInstallationPlaceCandidates;
	bombInstallationPlaceCandidates.reserve(mstCellMax.y * mstCellMax.x);
	for (int y = 0; y < mstCellMax.y; y++)
	{
		std::vector<ONE_CELL_DATA> oneLineCellData;
		oneLineCellData.reserve(mstCellMax.x);
		for (int x = 0; x < mstCellMax.x; x++)
		{
			ONE_CELL_DATA oneCellData = ONE_CELL_DATA();

			// if(選択している場所の周辺ではない)
			if ((abs(y - mstSelectPos.y) > 1) ||
				(abs(x - mstSelectPos.x) > 1))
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
			VECTOR_2 addSurroundingBombNumberPos = bombPos + mstGridNeighborOffsetsPoss[j];
			if (IsOutMineSweeperField(addSurroundingBombNumberPos))
			{
				// フィールド外
				continue;
			}

			mstAllCellData[addSurroundingBombNumberPos.y][addSurroundingBombNumberPos.x].surroundingBombNumber++;
		}
	}
}

// マインスイーパー開始
void MineSweeper::StartMineSweeper()
{
	// 外部で設定するようにする
	{
		mstCellMax.y = 5;
		mstCellMax.x = 5;
		munBombNumber = 5;
	}

	// セルをすべて設定
	AllCellSetting();
	// 選択しているセルを開ける
	SelectCellOpen();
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
		unsigned short suspicionKeyBit = mpKeyState->GetMineSweeperAllDownKeyFlags().GetNumber(0x1ff, KEY_MINE_SWEEPER_TYPE::SUSPICION_1);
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
	}


	// 処理をする
	switch (processNumber)
	{
	case CELL_PROCESS_TYPE::OPEN:
		if ((GetSelectCellData()->cellState == CELL_STATE::OPEN) ||
			(GetSelectCellData()->cellState == CELL_STATE::FLAG_INSTALLATION))
		{
			break;
		}

		// セルを開ける
		if (GetSelectCellData()->bombFlag)
		{
			GetSelectCellData()->cellState = CELL_STATE::EXPLOSION;
			meGameState = GAME_STATE::GAME_OVER_EXPLOSION;
		}
		else
		{
			// 周囲に0なら周りも開ける
			SelectCellOpen();
		}

		GetSelectCellData()->cellDataChangeFlag = true;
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
		break;

	case CELL_PROCESS_TYPE::NONE:
		// 何もしない
		break;

	default:// エスケープシーケンス用
		GetSelectCellData()->escapeSequenceString = SUSPICION_ESCAPE_SEQUENCE[(int)processNumber - (int)CELL_PROCESS_TYPE::SUSPICION_1];
		GetSelectCellData()->cellDataChangeFlag = true;
		break;
	}
}

// 選択セルを開ける
void MineSweeper::SelectCellOpen()
{
	std::queue<VECTOR_2> nextCheckCell;
	
	// 選択セル(セル情報変更フラグは外で有効化)
	GetSelectCellData()->cellState = CELL_STATE::OPEN;
	if (GetSelectCellData()->surroundingBombNumber == 0)
	{
		nextCheckCell.push(mstSelectPos);
	}

	while (!nextCheckCell.empty())
	{
		VECTOR_2 checkPos = nextCheckCell.front();
		nextCheckCell.pop();

		for (int i = 0; i < 8; i++)
		{
			VECTOR_2 checkCellPos = checkPos + mstGridNeighborOffsetsPoss[i];

			if (IsOutMineSweeperField(checkCellPos) || // マインスイーパーのフィールドから、はみ出てないかを確認
				(mstAllCellData[checkCellPos.y][checkCellPos.x].cellState == CELL_STATE::OPEN) // セルが空いているかを確認
				)
			{
				continue;
			}

			mstAllCellData[checkCellPos.y][checkCellPos.x].cellState = CELL_STATE::OPEN;
			mstAllCellData[checkCellPos.y][checkCellPos.x].cellDataChangeFlag = true;
			if (mstAllCellData[checkCellPos.y][checkCellPos.x].surroundingBombNumber == 0)
			{
				nextCheckCell.push(checkCellPos);
			}
		}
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

	SetDrawPos_MineSweeperField(mstSelectPos);
}

// 一セル描画
void MineSweeper::DrawOneCell(VECTOR_2 pos, ONE_CELL_DATA* sellData)
{
	if (!sellData->cellDataChangeFlag && (sellData->cellState != CELL_STATE::EXPLOSION))
	{
		return;
	}

	SetDrawPos_MineSweeperField(pos);

	std::cout << sellData->escapeSequenceString;

	switch (sellData->cellState)
	{
	case CELL_STATE::OPEN:
		if (sellData->surroundingBombNumber == 0)
		{
			std::cout << "■";
		}
		else if (sellData->drawNumberFlag)
		{
			std::cout << sellData->surroundingBombNumber;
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

// 描画ポジション設定 マインスイーパーフィールド
void MineSweeper::SetDrawPos_MineSweeperField(VECTOR_2 pos)
{
	std::cout << "\x1b[" << pos.y + mstDrawPos.y + 1 << ";" << pos.x + mstDrawPos.x + 1 << "H";
}

// 描画ポジション設定 マインスイーパーフィールド
void MineSweeper::SetDrawPos_MineSweeperField(int x, int y)
{
	std::cout << "\x1b[" << y + mstDrawPos.y + 1 << ";" << x + mstDrawPos.x + 1 << "H";
}

// マインスイーパーのフィールド外か調べる
bool MineSweeper::IsOutMineSweeperField(VECTOR_2 pos) const
{
	if ((pos.y < 0) || (mstCellMax.y <= pos.y) || // 縦から、はみ出てないかを確認
		(pos.x < 0) || (mstCellMax.x <= pos.x))   // 横から、はみ出てないかを確認
	{
		return true;
	}

	return false;
}