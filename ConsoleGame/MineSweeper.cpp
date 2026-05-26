#include <iostream>
#include <chrono>
#include <mutex>
#include <thread>
#include <vector>
#include "winsock_wrapper.h"

#include "KeyStateData.h"
#include "MineSweeperData.h"
#include "TimeData.h"

#include "KeyState.h"
#include "MineSweeper.h"

MineSweeper::MineSweeper()
: mpKeyState(new KeyState())
, mstDrawPos()
, mstSelectPos(0, 0)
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
		
		if (1)
		{
			for (int y = 0; y < 5; y++)
			{
				std::vector<ONE_CELL_DATA> oneLineCellData;
				oneLineCellData.clear();
				for (int x = 0; x < 5; x++)
				{
					ONE_CELL_DATA oneCellData = ONE_CELL_DATA();

					oneLineCellData.push_back(oneCellData);
				}
				mstAllCellData.push_back(oneLineCellData);
			}
			mstAllCellData[0][0].cellState = CELL_STATE::EXPLOSION;
			mstAllCellData[0][1].cellState = CELL_STATE::OPEN;
			mstAllCellData[0][2].cellState = CELL_STATE::FLAG_INSTALLATION;

			mstDrawPos.y = 5;
			mstDrawPos.x = 5;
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

	switch (meGameState)
	{
	case GAME_STATE::IN_COMMUNICATING:
		break;

	case GAME_STATE::GAME_SETTING:
		break;

	case GAME_STATE::GAME_LOOP:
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
	DrawAllCell();	// セル描画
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
	if ((sellData->cellState != CELL_STATE::EXPLOSION) && (sellData->cellState == sellData->preDrawCellState))
	{
		return;
	}

	std::cout << "\x1b[" << pos.y + mstDrawPos.y + 1 << ";" << pos.x + mstDrawPos.x + 1 << "H";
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
		if (((sellData->preExplosionDesignTime + 250u) <= mstNowTimeData) || (sellData->cellState != sellData->preDrawCellState))
		{
			std::cout << EXPLOSION_DESIGN[sellData->explosionDesignNumber];
			sellData->explosionDesignNumber = (sellData->explosionDesignNumber + 1) % EXPLOSION_DESIGN_MAX;
			sellData->preExplosionDesignTime = mstNowTimeData;
		}
		break;
	}

	sellData->preDrawCellState = sellData->cellState;
}