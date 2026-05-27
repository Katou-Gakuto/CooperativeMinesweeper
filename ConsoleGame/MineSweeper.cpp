#include <iostream>
#include <chrono>
#include <mutex>
#include <thread>
#include <vector>
#include "winsock_wrapper.h"

#include "BitFlag.h"
#include "KeyStateData.h"
#include "MineSweeperData.h"
#include "TimeData.h"

#include "KeyState.h"
#include "MineSweeper.h"

MineSweeper::MineSweeper()
: mpKeyState(new KeyState())
, mstDrawPos(5, 5)
, mstSelectPos(0, 0)
, mstCellMax(0, 0)
, mstAllCellData()
, mstCommunicationOneCellData()
, mmtCommunicationDataMutex()
, mmtCommunicationFlagMutex()
, mtrCommunicationDataGetProcessThread()
, meGameState(GAME_STATE::IN_COMMUNICATING)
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
		mstSelectPos = VECTOR_2();
		
		if (1)
		{
			mstCellMax.y = 5;
			mstCellMax.x = 5;

			for (int y = 0; y < mstCellMax.y; y++)
			{
				std::vector<ONE_CELL_DATA> oneLineCellData;
				oneLineCellData.clear();
				for (int x = 0; x < mstCellMax.x; x++)
				{
					ONE_CELL_DATA oneCellData = ONE_CELL_DATA();

					oneLineCellData.push_back(oneCellData);
				}
				mstAllCellData.push_back(oneLineCellData);
			}
			mstAllCellData[0][0].cellState = CELL_STATE::EXPLOSION;
			mstAllCellData[0][1].cellState = CELL_STATE::OPEN;
			mstAllCellData[0][2].cellState = CELL_STATE::FLAG_INSTALLATION;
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
	
	{// デバック用
	SetSelectCell();
	CellProcess();
	}
	switch (meGameState)
	{
	case GAME_STATE::IN_COMMUNICATING:
		break;

	case GAME_STATE::GAME_SETTING:
		break;

	case GAME_STATE::GAME_LOOP:
		// セル選択位置設定
		SetSelectCell();

		// セル処理
		break;

	case GAME_STATE::GAME_OVER_EXPLOSION:
		break;

	case GAME_STATE::RESULT:
		break;
	}
}

// 描画
void MineSweeper::Draw()
{
	{// デバック用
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
	if (mpKeyState->GetMineSweeperKeyDown_Board(KEY_MINE_SWEEPER_TYPE::UP))
	{
		mstSelectPos.y--;
	}
	// 下変更
	if (mpKeyState->GetMineSweeperKeyDown_Board(KEY_MINE_SWEEPER_TYPE::DOWN))
	{
		mstSelectPos.y++;
	}
	// 左変更
	if (mpKeyState->GetMineSweeperKeyDown_Board(KEY_MINE_SWEEPER_TYPE::LEFT))
	{
		mstSelectPos.x--;
	}
	// 右変更
	if (mpKeyState->GetMineSweeperKeyDown_Board(KEY_MINE_SWEEPER_TYPE::RIGHT))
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

// セル処理
void MineSweeper::CellProcess()
{
	CELL_PROCESS_TYPE processNumber = CELL_PROCESS_TYPE::NONE;

	// 優先度順に処理をするかを判定
	if (mpKeyState->GetMineSweeperKeyDown_Board(KEY_MINE_SWEEPER_TYPE::FLAG))
	{
		processNumber = CELL_PROCESS_TYPE::FLAG_INSTALLATION;
	}
	else if (mpKeyState->GetMineSweeperKeyDown_Board(KEY_MINE_SWEEPER_TYPE::OPEN))
	{
		processNumber = CELL_PROCESS_TYPE::OPEN;
	}
	else if (mpKeyState->GetMineSweeperKeyDown_Board(KEY_MINE_SWEEPER_TYPE::SUSPICION))
	{
		unsigned short suspicionKeyBit = mpKeyState->GetMineSweeperAllDownKeyFlags_Board().GetNumber(0x1ff, KEY_MINE_SWEEPER_TYPE::SUSPICION_1);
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
		if ((mstAllCellData[mstSelectPos.y][mstSelectPos.x].cellState == CELL_STATE::OPEN) ||
			(mstAllCellData[mstSelectPos.y][mstSelectPos.x].cellState == CELL_STATE::FLAG_INSTALLATION))
		{
			break;
		}
		// TODO:
		mstAllCellData[mstSelectPos.y][mstSelectPos.x].drawUpdateFlag = true;
		break;

	case CELL_PROCESS_TYPE::FLAG_INSTALLATION:
		mstAllCellData[mstSelectPos.y][mstSelectPos.x].drawUpdateFlag = true;
		break;

	case CELL_PROCESS_TYPE::NONE:
		// 何もしない
		break;

	default:// エスケープシーケンス用
		mstAllCellData[mstSelectPos.y][mstSelectPos.x].escapeSequenceString = SUSPICION_ESCAPE_SEQUENCE[(int)processNumber - (int)CELL_PROCESS_TYPE::SUSPICION_1];
		mstAllCellData[mstSelectPos.y][mstSelectPos.x].drawUpdateFlag = true;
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

	SetDrawPos_MineSweeperField(mstSelectPos);
}

// 一セル描画
void MineSweeper::DrawOneCell(VECTOR_2 pos, ONE_CELL_DATA* sellData)
{
	if (!sellData->drawUpdateFlag && (sellData->cellState != CELL_STATE::EXPLOSION))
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
		break;

	case CELL_STATE::CLOSE:
		std::cout << "□";
		break;

	case CELL_STATE::FLAG_INSTALLATION:
		std::cout << "×";
		break;

	case CELL_STATE::EXPLOSION:
		if (((sellData->preExplosionDesignTime + 250u) <= mstNowTimeData) || sellData->drawUpdateFlag)
		{
			std::cout << EXPLOSION_DESIGN[sellData->explosionDesignNumber];
			sellData->explosionDesignNumber = (sellData->explosionDesignNumber + 1) % EXPLOSION_DESIGN_MAX;
			sellData->preExplosionDesignTime = mstNowTimeData;
		}
		break;
	}

	sellData->drawUpdateFlag = false;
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