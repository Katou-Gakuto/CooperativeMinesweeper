#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

#include "KeyState.h"
#include "MineSweeperData.h"
#include "MineSweeper.h"


MineSweeper::MineSweeper()
: mpKeyState(new KeyState())
, mstDrawPos()
, mstSelectPos(0, 0)
, mstAllCellData()
, mstCommunicationOneCellData()
, mmtCommunicationDataMutex()
, mtrCommunicationDataGetProcessThread(CommunicationDataGetProcess)
, meGameState(GAME_STATE::IN_COMMUNICATING)
, mbCommunicationFlag(false)
, mbCommunicationEndFlag(false)
{
}
MineSweeper::~MineSweeper()
{
	
}

// 初期化
void MineSweeper::Init()
{
	system("cls"); // コンソール画面をクリア

	// ゲーム情報初期化
	{
		mstAllCellData.clear();

		// 通信情報の伝達が終了してから初期化
		std::lock_guard<std::mutex> lock(mmtCommunicationDataMutex);
		mstCommunicationOneCellData.clear();
		mbCommunicationFlag = false;
	}
}

// 更新
void MineSweeper::Update()
{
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
	for (int y = 0; y < mstAllCellData.size(); y++)
	{
		for (int x = 0; x < mstAllCellData[y].size(); x++)
		{
		}
	}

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

// 終了
void MineSweeper::Finalize()
{
	// スレッド終了させる
	mbCommunicationEndFlag = true;

	// キー状態ポインタ削除
	delete mpKeyState;

	// スレッド終了待ち
	mtrCommunicationDataGetProcessThread.join();
}

// 通信情報取得処理
void MineSweeper::CommunicationDataGetProcess()
{
	while (!mbCommunicationEndFlag)
	{
	}
}

// 一セル描画
void MineSweeper::DrawOneCell(VECTOR_2 pos, ONE_CELL_DATA sellData)
{
	std::cout << "\x1b[" << pos.y + mstDrawPos.y << "; " << pos.x + mstDrawPos.x << "H";
	switch (sellData.cellState)
	{
	case CELL_STATE::OPEN:
		if (sellData.surroundingBombNumber == 0)
		{
			std::cout << "　";
		}
		else if (sellData.drawNumberFlag)
		{
			std::cout << sellData.surroundingBombNumber;
		}
		break;

	case CELL_STATE::CLOSE:
		std::cout << "□";
		break;

	case CELL_STATE::FLAG_INSTALLATION:
		std::cout << "×";
		break;

	case CELL_STATE::EXPLOSION:
		std::cout << EXPLOSION_DESIGN[];
		break;
	}
}