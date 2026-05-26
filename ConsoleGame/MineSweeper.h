#pragma once
#include <mutex>
#include <thread>
#include <vector>

#include "MineSweeperData.h"
#include "TimeData.h"

class KeyState;
/*協力マインスイーパー(数字が欠けてる)*/
/*
* キー取得　〇
* マインスイーパー基礎
* ホストが基本設定時は主導
* マインスイーパプレーンを通信で
* マインスイーパー欠けを通信で
* コメント機能　→　フラッグとは別にこことここを迷っているを出す
*/

// マインスイーパー
class MineSweeper
{
private:
	// キー状態
	KeyState* mpKeyState;

	// 時間
	TIME_DATA mstNowTimeData;

	// 1フレーム時間
	static constexpr uint32_t mulOneFrameTime = 17;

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

	// 通信フラグミューテックス
	std::mutex mmtCommunicationFlagMutex;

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

	// ゲーム中フラグ
	bool mbGameLoopFlag;

	// 爆発絵柄最大数
	static constexpr unsigned int EXPLOSION_DESIGN_MAX = 4;

	// 爆発絵柄
	static constexpr char EXPLOSION_DESIGN[EXPLOSION_DESIGN_MAX] = { '.', '*', 'X', '#'};


public:
	MineSweeper();
	~MineSweeper();

	/// <summary>
	/// 通信開始
	/// </summary>
	void StartCommunication();

private:
	/// <summary>
	/// 初期化
	/// </summary>
	void Init();
public:
	/// <summary>
	/// ゲーム処理をするか確認
	/// </summary>
	/// <returns>ゲーム処理するなら「true」</returns>
	bool GameProcessIsConfirmation();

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

	/// <summary>
	/// ゲームループフラグ
	/// </summary>
	/// <returns></returns>
	bool GetGameLoopFlag();

private:
	/// <summary>
	/// 通信情報取得処理
	/// </summary>
	void CommunicationDataGetProcess();

	/// <summary>
	/// 全セル描画
	/// </summary>
	void DrawAllCell();

	/// <summary>
	/// 一セル描画
	/// </summary>
	/// <param name="pos">描画座標</param>
	/// <param name="sellData">セル情報</param>
	void DrawOneCell(VECTOR_2 pos, ONE_CELL_DATA* sellData);
};