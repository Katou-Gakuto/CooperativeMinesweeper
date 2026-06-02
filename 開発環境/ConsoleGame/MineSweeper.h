#pragma once
#include <mutex>
#include <random>
#include <thread>
#include <vector>

#include "CommunicationData.h"
#include "MineSweeperData.h"
#include "TimeData.h"

class KeyState;
/*協力マインスイーパー(数字が欠けてる)*/
/*【作業予定】
* キー取得　〇
* マインスイーパー基礎 〇
* 通信以外のゲームループ実装〇
* 通信実装
* 通信独自システム実装
*/
/*メモ
* // たぶん5月20日くらいから作っている
* ホストが基本設定時は主導
* マインスイーパプレーンを通信で
* マインスイーパー欠けを通信で
* コメント機能　→　フラッグとは別にこことここを疑っているを出す
* 数字色を変える
* 余裕があれば音を出す
* スクロール量取得＆設定
* 
* 追加事項
* ルール説明
* 残り旗の数
* はてなと見分けがむずいから色変える
* ?は開けれないようにする
* 旗が開けられないか確認
//--------------------------------------------------------//
// ここにゲーム文字表示                                   //
//                                                        //
//--------------------------------------------------------//
    0 1 2 3 4
  +-----------+
0 | . . . . . |
1 | . 1 1 . . |
2 | . 1[F]. . |
3 | . . . . . |
4 | . . . . . |
  +-----------+
* 
#include <windows.h>

void hideCursor() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE; // 非表示
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void showCursor() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = TRUE; // 表示
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}
* 
* 通信構造メモ
* main
* {
*	{LOOP
*		switch()
*		{
*		/--
*		通信接続
*		--/
* 
*		/--
*		ホストならデータを送る　ゲストならデータを取得する(サイズと選択位置のみ)　決定で一気にホストが渡す　ゲストが受け取れたらホストにOKを出す
*		--/
* 
*		/--
*		互いに変更したものを送りあう
*		--/
* 
*		/--
*		互いに爆発描画終わったらリザルト
*		--/
* 
*		/--
*		互いに選ぶ(片方がもう一度以外を選べばもう一度は選べなくなる)
*		もう一度を選んだ後にもう一方が選ばなかったら通信接続からやり直す
*		一人では通信しょりを飛ばしてスレッドを生成せずに遊ぶ
*		--/
*		}
*	}
* }
* データ構造は最初に種類(指令)
* サイズなどのゲームルール情報
* 一セルごとの情報(現在使っているものとは別で用意 オペレーターで代入できるようにする(逆もしかり))
* 指令種類(セル情報、サイズなどゲームルール情報、ゲームルール決定、データ受け取り完了、ゲームクリア、ゲームオーバー、切断、選択)
*/

// マインスイーパー
class MineSweeper
{
private:
	// 乱数生成用(メルセンヌ・ツイスター)
	std::mt19937 mmtRandMT;

	// キー状態
	KeyState* mpKeyState;

	// 時間
	TIME_DATA mstNowTimeData;

	// ゲームオーバー時一つずつ爆発する時間
	TIME_DATA mstPreGameOverExplosioTime;

	// 1フレーム時間
	static constexpr uint32_t mulOneFrameTime = 17;

	// プレイヤー情報
	PLAYER_DATA mstPlayerDatas[PLAYER_TYPE::PLAYER_MAX];

	// 描画ポジション
	VECTOR_2 mstDrawPos;

	// ゲームルール
	GAME_RULE mstGameRule;

	// セル情報
	std::vector<std::vector<ONE_CELL_DATA>> mstAllCellData;

	// 通信情報
	std::vector<ONE_COMMUNICATION_DATA> mstOneCommunicationData;

	// 通信情報ミューテックス
	std::mutex mmtCommunicationDataMutex;

	// 通信フラグミューテックス
	std::mutex mmtCommunicationFlagMutex;

	// 通信情報取得処理スレッド
	std::thread mtrCommunicationDataGetProcessThread;

	// ゲーム状態
	GAME_STATE meGameState;

	// 次のゲーム状態
	GAME_STATE meNextGameState;

	// 爆弾の数
	unsigned int munBombNumber;

	// 通信フラグ
	bool mbCommunicationFlag;

	// 通信終了フラグ
	bool mbCommunicationEndFlag;

	// ホストフラグ
	bool mbHostFlag;

	// ゲームルール決定フラグ
	bool mbGameRuleDecisionFlag;

	// ゲーム中フラグ
	bool mbGameLoopFlag;

	// 爆発絵柄最大数
	static constexpr unsigned int EXPLOSION_DESIGN_MAX = 4;
	// 爆発絵柄
	static constexpr char EXPLOSION_DESIGN[EXPLOSION_DESIGN_MAX] = { '*', '@', '#', ' '};

	// エスケープシーケンス最大数
	static constexpr unsigned int ESCAPE_SEQUENCE_MAX = 20;
	// TODO_: 別の場所にそしてstaticに　それとそれぞれ色変えて
	// 疑いエスケープシーケンス
	const char SUSPICION_ESCAPE_SEQUENCE[SUSPICION_ESCAPE_SEQUENCE_TYPE::COMMUNICATION_SUSPICION_ESCAPE_SEQUENCE_MAX][ESCAPE_SEQUENCE_MAX] =
	{
	// こちらの色
	"\x1b[48;5;231m",
	"\x1b[48;5;159m",
	"\x1b[48;5;14m",
	"\x1b[48;5;18m",
	"\x1b[48;5;22m",
	"\x1b[48;5;47m",
	"\x1b[48;5;226m",
	"\x1b[48;5;214m",
	"\x1b[48;5;196m",
	"\x1b[0m",

	// 相手の色
	"\x1b[6;48;5;231m",
	"\x1b[6;48;5;159m",
	"\x1b[6;48;5;14m",
	"\x1b[6;48;5;18m",
	"\x1b[6;48;5;22m",
	"\x1b[6;48;5;47m",
	"\x1b[6;48;5;226m",
	"\x1b[6;48;5;214m",
	"\x1b[6;48;5;196m",
	"\x1b[0m"
	};

	// 数字エスケープシーケンス
	const char NUMBER_ESCAPE_SEQUENCE[8][ESCAPE_SEQUENCE_MAX] =
	{
	"\x1b[38;5;33m",
	"\x1b[38;5;76m",
	"\x1b[38;5;202m",
	"\x1b[38;5;4m",
	"\x1b[38;5;88m",
	"\x1b[38;5;208m",
	"\x1b[38;5;227m",
	"\x1b[38;5;220m",
	};

	// TODO_: 別の場所にそしてstaticに
	// マインスイーパー用：周囲8マスの相対座標
	static constexpr VECTOR_2 GRID_NEIGHBOR_OFFSETS_POSS[8] = {
		VECTOR_2(-1, -1), VECTOR_2(-1, 0), VECTOR_2(-1, 1),
		VECTOR_2( 0, -1),                  VECTOR_2( 0, 1),
		VECTOR_2( 1, -1), VECTOR_2( 1, 0), VECTOR_2( 1, 1),
	};


	// TODO_: 別の場所にそしてstaticに
	// マインスイーパ　フィールドサイズ(最大と最小)
	static constexpr  VECTOR_2 MINE_SWEEPER_MIN = VECTOR_2(5, 5);
	static constexpr  VECTOR_2 MINE_SWEEPER_MAX = VECTOR_2(39, 24);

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
	/// 受け取った通信情報を処理する
	/// </summary>
	void CommunicationReceivedData();

	/// <summary>
	/// 通信相手に情報を送る
	/// </summary>
	/// <param name="oneCommunicationData">1通信で送る情報</param>
	void CommunicationSendData(ONE_COMMUNICATION_DATA& oneCommunicationData);

	/// <summary>
	/// 通信情報　構造体→char
	/// </summary>
	/// <param name="oneCommunicationData">通信情報構造体</param>
	/// <returns>通信情報char</returns>
	std::vector<char> CommunicationStructDataToCommunicationCharData(ONE_COMMUNICATION_DATA oneCommunicationData);

	/// <summary>
	/// 通信情報設定　int→vectorChar
	/// </summary>
	/// <param name="number">入力値</param>
	/// <param name="vectorChar">設定される変数</param>
	void CommunicationSetIntToVectorChar(int number, std::vector<char>* vectorChar);

	/// <summary>
	/// 通信情報　char→構造体
	/// </summary>
	/// <param name="communicationCharData">通信情報char</param>
	/// <returns>通信情報構造体</returns>
	ONE_COMMUNICATION_DATA CommunicationCharDataToCommunicationStructData(std::vector<char>& communicationCharData);

	/// <summary>
	/// 通信情報設定　vectorChar→int
	/// </summary>
	/// <param name="number">設定される変数</param>
	/// <param name="vectorChar">入力値</param>
	/// <param name="vectorCharIndex">入力開始個所</param>
	void CommunicationSetVectorCharToInt(int* number, std::vector<char> vectorChar, int vectorCharIndex);

	/// <summary>
	/// 通信切断
	/// </summary>
	void CommunicationCutting();

	/// <summary>
	/// セルのサイズと開始位置を設定
	/// </summary>
	void CellSizeAndStartPosSetting();

	/// <summary>
	/// 選択セル取得
	/// </summary>
	/// <returns>セル情報</returns>
	inline ONE_CELL_DATA* GetSelectCellData() { return &mstAllCellData[mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectPos.y][mstPlayerDatas[PLAYER_TYPE::MY_PLAYER].selectPos.x]; }

	/// <summary>
	/// 選択セル設定
	/// </summary>
	void SetSelectCell();

	/// <summary>
	/// キーによってベクトルを変更する
	/// </summary>
	/// <param name="changeVec">変更ベクトル</param>
	/// <param name="max">変更値最大</param>
	bool ChangeVectorByKey(VECTOR_2* changeVec, VECTOR_2 max, VECTOR_2 min = VECTOR_2(0, 0));

	/// <summary>
	/// 全セルを設定
	/// </summary>
	void AllCellSetting();

	/// <summary>
	/// マインスイーパー開始
	/// </summary>
	void StartMineSweeper();

	/// <summary>
	/// セル処理
	/// </summary>
	void CellProcess();

	/// <summary>
	/// セルを開ける
	/// </summary>
	void CellOpen(VECTOR_2 openCellPos);

	/// <summary>
	/// 開ける事が可能なセルの数を減らす
	/// </summary>
	void ReduceOpenPossibleCellNumber();

	/// <summary>
	/// リザルト設定
	/// </summary>
	void SetResult();

	/// <summary>
	/// リザルト選択変更
	/// </summary>
	void ResultSelectChange();

	/// <summary>
	/// リザルト選択決定
	/// </summary>
	void ResultSelectDecision();

	/// <summary>
	/// リザルト描画
	/// </summary>
	void DrawResult();

	/// <summary>
	/// 状態変化時描画
	/// </summary>
	void DrawStateChange();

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

	/// <summary>
	/// フィールドサイズ変更時に範囲外となったフィールドの描画を削除する
	/// </summary>
	/// <param name="preFieldSize">前のフィールドサイズ</param>
	/// <param name="fieldSize">現在のフィールドサイズ</param>
	void CleanupFieldsAfterResize(VECTOR_2 preFieldSize, VECTOR_2 fieldSize);

	/// <summary>
	/// 選択ポジション描画
	/// </summary>
	/// <param name="mySelectPos">自分の現在の選択座標</param>
	/// <param name="preMySelectPos">自分の前の選択座標</param>
	/// <param name="communicationSelectPos">通信相手の現在の選択座標</param>
	/// <param name="preCommunicationSelectPos">通信相手の前の選択座標</param>
	/// <param name="DrawType">描画種類</param>
	void DrawSelectPos(VECTOR_2 mySelectPos, VECTOR_2 preMySelectPos, VECTOR_2 communicationSelectPos, VECTOR_2 preCommunicationSelectPos, DRAW_TYPE drawType = DRAW_TYPE::ALL_DRAW);

	/// <summary>
	/// 描画ポジション設定 マインスイーパーフィールド
	/// </summary>
	/// <param name="pos">描画座標(マインスイーパー状のセル)</param>
	void SetDrawPos_MineSweeperField(VECTOR_2 pos) const;

	/// <summary>
	/// 描画ポジション設定 マインスイーパーフィールド
	/// </summary>
	/// <param name="x">描画座標X(マインスイーパー状のセル)</param>
	/// <param name="y">描画座標Y(マインスイーパー状のセル)</param>
	void SetDrawPos_MineSweeperField(int x, int y) const;

	/// <summary>
	/// マインスイーパーのフィールド外か調べる
	/// </summary>
	/// <param name="pos">確認するポジション</param>
	/// <returns>フィールド外なら「true」</returns>
	bool IsOutMineSweeperField(VECTOR_2 pos) const;
	/// <summary>
	/// マインスイーパーのフィールド外か調べる
	/// </summary>
	/// <param name="x">確認するポジションX</param>
	/// <param name="y">確認するポジションY</param>
	/// <returns>フィールド外なら「true」</returns>
	inline bool IsOutMineSweeperField(int x, int y) const { return IsOutMineSweeperField(VECTOR_2(x, y)); }
};