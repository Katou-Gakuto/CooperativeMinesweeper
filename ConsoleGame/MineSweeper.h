#pragma once
#include <mutex>
#include <thread>
#include <vector>
#include "MineSweeperData.h"

class KeyState;

/*
* キー取得してキーでコメントか操作か判定
* ホストが基本設定時は主導
* こちら側のみ作ってから通信
*/

class MineSweeper
{
private:
	// キー状態
	KeyState* mpKeyState;

	// 描画ポジション
	VECTOR_2 mstDrawPos;

	// 選択ポジション
	VECTOR_2 mstSelectPos;

	// セル情報
	std::vector<std::vector<ONE_CELL_DATA>> mstAllCellData;

	// 通信情報
	std::vector<COMMUNICATION_ONE_CELL_DATA> mstCommunicationOneCellData;

	// 通信情報ミューテックス
	std::mutex mmtCommunicationDataMutex;

	// 通信情報取得処理スレッド
	std::thread mtrCommunicationDataGetProcessThread;

	// ゲーム状態
	GAME_STATE meGameState;

	// 通信フラグ
	bool mbCommunicationFlag;

	// 通信終了フラグ
	bool mbCommunicationEndFlag;

	// ホストフラグ
	bool mbHostFlag;

	static constexpr unsigned int EXPLOSION_DESIGN_MAX = 4;

	// 爆発絵柄
	static constexpr char EXPLOSION_DESIGN[EXPLOSION_DESIGN_MAX] = { '.', '*', 'X', '#'};

public:
	MineSweeper();
	~MineSweeper();

	/// <summary>
	/// 初期化
	/// </summary>
	void Init();

	/// <summary>
	/// 更新
	/// </summary>
	void Update();

	/// <summary>
	/// 描画
	/// </summary>
	void Draw();

	/// <summary>
	/// 終了
	/// </summary>
	void Finalize();

private:
	/// <summary>
	/// 通信情報取得処理
	/// </summary>
	void CommunicationDataGetProcess();

	/// <summary>
	/// 一セル描画
	/// </summary>
	/// <param name="pos">描画座標</param>
	/// <param name="sellData">セル情報</param>
	void DrawOneCell(VECTOR_2 pos, ONE_CELL_DATA sellData);
};