#pragma once
#include <Windows.h>

#include "BitFlag.h"

#include "KeyStateData.h"
#include "MineSweeperData.h"



/*----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
* キー状態
*/
class KeyState
{

/*----------------------------------------------------------------------------------------------------
* 【共通】
*/
public:
	KeyState();
	~KeyState();

	/// <summary>
	/// キー状態更新
	/// </summary>
	void Update();

private:
	/// <summary>
	/// キー状態設定
	/// </summary>
	void SetKey();


/*----------------------------------------------------------------------------------------------------
* 【マインスイーパー用】
*/
private:
	/*
	* 上下左右
	* 開ける
	* 旗
	* 数字1～9(疑い度用)
	*/
	BIT_FLAG<unsigned short> musMineSweeperFlags[static_cast<int>(FLAG_TYPE::MAX)];


public:
	/// <summary>
	/// 押し始めたマンスイーパー関連キーフラグを全取得(キーボード)
	/// </summary>
	/// <returns>ビットフラグ</returns>
	inline BIT_FLAG<unsigned short> GetMineSweeperAllDownKeyFlags_Board() const { return musMineSweeperFlags[static_cast<int>(FLAG_TYPE::DOWN)]; }

	/// <summary>
	/// 押しているマンスイーパー関連キーフラグを全取得(キーボード)
	/// </summary>
	/// <returns>ビットフラグ</returns>
	inline BIT_FLAG<unsigned short> GetMineSweeperAllNowKeyFlags_Board() const { return musMineSweeperFlags[static_cast<int>(FLAG_TYPE::NOW)]; }

	/// <summary>
	/// 離したマンスイーパー関連キーフラグを全取得(キーボード)
	/// </summary>
	/// <returns>ビットフラグ</returns>
	inline BIT_FLAG<unsigned short> GetMineSweeperAllUpKeyFlags_Board() const { return musMineSweeperFlags[static_cast<int>(FLAG_TYPE::UP)]; }

	/*-----【指定のマンスイーパー関連キーが押しているなら「true」を返す(キーボード)】-----*/
	inline bool GetMineSweeperKey_Board(int keyNumber) const { return musMineSweeperFlags[static_cast<int>(FLAG_TYPE::NOW)].GetFlag_BitShift(keyNumber); }
	/*【指定のマンスイーパー関連キーが押しているなら「true」を返す(キーボード)】*/
	inline bool GetMineSweeperKey_Board(KEY_MINE_SWEEPER_TYPE keyNumber) const { return musMineSweeperFlags[static_cast<int>(FLAG_TYPE::NOW)].GetFlag_BitShift(keyNumber); }
	/*----------------------------------------------------------------------------*/
	/*-----【指定のマンスイーパー関連キーが押し始めた瞬間なら「true」を返す(キーボード)】-----*/
	inline bool GetMineSweeperKeyDown_Board(int keyNumber) const { return musMineSweeperFlags[static_cast<int>(FLAG_TYPE::DOWN)].GetFlag_BitShift(keyNumber); }
	/*【指定のマンスイーパー関連キーが押し始めた瞬間なら「true」を返す(キーボード)】*/
	inline bool GetMineSweeperKeyDown_Board(KEY_MINE_SWEEPER_TYPE keyNumber) const { return musMineSweeperFlags[static_cast<int>(FLAG_TYPE::DOWN)].GetFlag_BitShift(keyNumber); }
	/*--------------------------------------------------------------------------------*/
	/*-----【指定のマンスイーパー関連キーが離した瞬間なら「true」を返す(キーボード)】-----*/
	inline bool GetMineSweeperKeyUp_Board(int keyNumber) const { return musMineSweeperFlags[static_cast<int>(FLAG_TYPE::UP)].GetFlag_BitShift(keyNumber); }
	/*【指定のマンスイーパー関連キーが離した瞬間なら「true」を返す(キーボード)】*/
	inline bool GetMineSweeperKeyUp_Board(KEY_MINE_SWEEPER_TYPE keyNumber) const { return musMineSweeperFlags[static_cast<int>(FLAG_TYPE::UP)].GetFlag_BitShift(keyNumber); }
	/*----------------------------------------------------------------------------*/
		
	/// <summary>
	/// メッセージ取得
	/// </summary>
	/// <returns>MSG構造体</returns>
	MSG* GetMsg() { return &mdxsMsg; }

private:
	/*キーフラグ設定(マインスイーパー)*/
	void SetKey_MineSweeper();


/*----------------------------------------------------------------------------------------------------
* 【キーボード】
*/
private:
	// 文字操作系キーフラグズ
	BIT_FLAG<unsigned long long> mullWordFlags[static_cast<int>(FLAG_TYPE::MAX)];

	// 特殊キーフラグズ
	BIT_FLAG<unsigned long> mulSpecialFlags[static_cast<int>(FLAG_TYPE::MAX)];

	// テンキーフラグズ
	BIT_FLAG<unsigned short> mushNumpadFlags[static_cast<int>(FLAG_TYPE::MAX)];

	// トグル状態
	BIT_FLAG<unsigned char> mucToggleFlag;

public:


	/// <summary>
	/// 押し始めた文字操作系キーフラグを全取得(キーボード)
	/// </summary>
	/// <returns>ビットフラグ</returns>
	inline BIT_FLAG<unsigned long long> GetDownWordKeyFlags_Board() const { return mullWordFlags[static_cast<int>(FLAG_TYPE::DOWN)]; }

	/// <summary>
	/// 押している文字操作系キーフラグを全取得(キーボード)
	/// </summary>
	/// <returns>ビットフラグ</returns>
	inline BIT_FLAG<unsigned long long> GetNowWordKeyFlags_Board() const { return mullWordFlags[static_cast<int>(FLAG_TYPE::NOW)]; }

	/// <summary>
	/// 離した文字操作系キーフラグを全取得(キーボード)
	/// </summary>
	/// <returns>ビットフラグ</returns>
	inline BIT_FLAG<unsigned long long> GetUpWordKeyFlags_Board() const { return mullWordFlags[static_cast<int>(FLAG_TYPE::UP)]; }

	/*-----【指定の文字操作系キーが押しているなら「true」を返す(キーボード)】-----*/
	inline bool GetWordKey_Board(int keyNumber) const { return mullWordFlags[static_cast<int>(FLAG_TYPE::NOW)].GetFlag_BitShift(keyNumber); }
	/*【指定の文字操作系キーが押しているなら「true」を返す(キーボード)】*/
	inline bool GetWordKey_Board(KEY_BOARD_WORD keyNumber) const { return mullWordFlags[static_cast<int>(FLAG_TYPE::NOW)].GetFlag_BitShift(keyNumber); }
	/*----------------------------------------------------------------------------*/
	/*-----【指定の文字操作系キーが押し始めた瞬間なら「true」を返す(キーボード)】-----*/
	inline bool GetWordKeyDown_Board(int keyNumber) const { return mullWordFlags[static_cast<int>(FLAG_TYPE::DOWN)].GetFlag_BitShift(keyNumber); }
	/*【指定の文字操作系キーが押し始めた瞬間なら「true」を返す(キーボード)】*/
	inline bool GetWordKeyDown_Board(KEY_BOARD_WORD keyNumber) const { return mullWordFlags[static_cast<int>(FLAG_TYPE::DOWN)].GetFlag_BitShift(keyNumber); }
	/*--------------------------------------------------------------------------------*/
	/*-----【指定の文字操作系キーが離した瞬間なら「true」を返す(キーボード)】-----*/
	inline bool GetWordKeyUp_Board(int keyNumber) const { return mullWordFlags[static_cast<int>(FLAG_TYPE::UP)].GetFlag_BitShift(keyNumber); }
	/*【指定の文字操作系キーが離した瞬間なら「true」を返す(キーボード)】*/
	inline bool GetWordKeyUp_Board(KEY_BOARD_WORD keyNumber) const { return mullWordFlags[static_cast<int>(FLAG_TYPE::UP)].GetFlag_BitShift(keyNumber); }
	/*----------------------------------------------------------------------------*/


	/// <summary>
	/// 押し始めた特殊キーフラグを全取得(キーボード)
	/// </summary>
	inline BIT_FLAG<unsigned long> GetDownSpecialKeyFlags_Board() const { return mulSpecialFlags[static_cast<int>(FLAG_TYPE::DOWN)]; }

	/// <summary>
	/// 押している特殊キーフラグを全取得(キーボード)
	/// </summary>
	inline BIT_FLAG<unsigned long> GetNowSpecialKeyFlags_Board() const { return mulSpecialFlags[static_cast<int>(FLAG_TYPE::NOW)]; }

	/// <summary>
	/// 離した特殊キーフラグを全取得(キーボード)
	/// </summary>
	inline BIT_FLAG<unsigned long> GetUpSpecialKeyFlags_Board() const { return mulSpecialFlags[static_cast<int>(FLAG_TYPE::UP)]; }
	/*-----【指定の特殊キーが押しているなら「true」を返す(キーボード)】-----*/
	inline bool GetSpecialKey_Board(int keyNumber) const { return mulSpecialFlags[static_cast<int>(FLAG_TYPE::NOW)].GetFlag_BitShift(keyNumber); }
	/*【指定の特殊キーが押しているなら「true」を返す(キーボード)】*/
	inline bool GetSpecialKey_Board(KEY_BOARD_SPECIAL keyNumber) const { return mulSpecialFlags[static_cast<int>(FLAG_TYPE::NOW)].GetFlag_BitShift(keyNumber); }
	/*----------------------------------------------------------------------*/
	/*-----【指定の特殊キーが押し始めた瞬間なら「true」を返す(キーボード)】-----*/
	inline bool GetSpecialKeyDown_Board(int keyNumber) const { return mulSpecialFlags[static_cast<int>(FLAG_TYPE::DOWN)].GetFlag_BitShift(keyNumber); }
	/*【指定の特殊キーが押し始めた瞬間なら「true」を返す(キーボード)】*/
	inline bool GetSpecialKeyDown_Board(KEY_BOARD_SPECIAL keyNumber) const { return mulSpecialFlags[static_cast<int>(FLAG_TYPE::DOWN)].GetFlag_BitShift(keyNumber); }
	/*--------------------------------------------------------------------------*/
	/*-----【指定の特殊キーが離した瞬間なら「true」を返す(キーボード)】-----*/
	inline bool GetSpecialKeyUp_Board(int keyNumber) const { return mulSpecialFlags[static_cast<int>(FLAG_TYPE::UP)].GetFlag_BitShift(keyNumber); }
	/*【指定の特殊キーが離した瞬間なら「true」を返す(キーボード)】*/
	inline bool GetSpecialKeyUp_Board(KEY_BOARD_SPECIAL keyNumber) const { return mulSpecialFlags[static_cast<int>(FLAG_TYPE::UP)].GetFlag_BitShift(keyNumber); }
	/*--------------------------------------------------------------------------*/


	/// <summary>
	/// 押し始めたテンキーキーフラグを全取得(キーボード)
	/// </summary>
	inline BIT_FLAG<unsigned short> GetDownNumpadKeyFlags_Board() const { return mushNumpadFlags[static_cast<int>(FLAG_TYPE::DOWN)]; }

	/// <summary>
	/// 押しているテンキーキーフラグを全取得(キーボード)
	/// </summary>
	inline BIT_FLAG<unsigned short> GetNowNumpadKeyFlags_Board() const { return mushNumpadFlags[static_cast<int>(FLAG_TYPE::NOW)]; }

	/// <summary>
	/// 離したテンキーキーフラグを全取得(キーボード)
	/// </summary>
	inline BIT_FLAG<unsigned short> GetUpNumpadKeyFlags_Board() const { return mushNumpadFlags[static_cast<int>(FLAG_TYPE::UP)]; }
	/*-----【指定のテンキーキーが押しているなら「true」を返す(キーボード)】-----*/
	inline bool GetNumpadKey_Board(int keyNumber) const { return mushNumpadFlags[static_cast<int>(FLAG_TYPE::NOW)].GetFlag_BitShift(keyNumber); }
	/*【指定のテンキーキーが押しているなら「true」を返す(キーボード)】*/
	inline bool GetNumpadKey_Board(KEY_BOARD_NUM_PAD keyNumber) const { return mushNumpadFlags[static_cast<int>(FLAG_TYPE::NOW)].GetFlag_BitShift(keyNumber); }
	/*--------------------------------------------------------------------------*/
	/*-----【指定のテンキーキーが押し始めた瞬間なら「true」を返す(キーボード)】-----*/
	inline bool GetNumpadKeyDown_Board(int keyNumber) const { return mushNumpadFlags[static_cast<int>(FLAG_TYPE::DOWN)].GetFlag_BitShift(keyNumber); }
	/*【指定のテンキーキーが押し始めた瞬間なら「true」を返す(キーボード)】*/
	inline bool GetNumpadKeyDown_Board(KEY_BOARD_NUM_PAD keyNumber) const { return mushNumpadFlags[static_cast<int>(FLAG_TYPE::DOWN)].GetFlag_BitShift(keyNumber); }
	/*------------------------------------------------------------------------------*/
	/*-----【指定のテンキーキーが離した瞬間なら「true」を返す(キーボード)】-----*/
	inline bool GetNumpadKeyUp_Board(int keyNumber) const { return mushNumpadFlags[static_cast<int>(FLAG_TYPE::UP)].GetFlag_BitShift(keyNumber); }
	/*【指定のテンキーキーが離した瞬間なら「true」を返す(キーボード)】*/
	inline bool GetNumpadKeyUp_Board(KEY_BOARD_NUM_PAD keyNumber) const { return mushNumpadFlags[static_cast<int>(FLAG_TYPE::UP)].GetFlag_BitShift(keyNumber); }
	/*--------------------------------------------------------------------------*/

	/// <summary>
	/// トグル状態全取得(キーボード)
	/// </summary>
	inline BIT_FLAG<unsigned char> GetAllToggleState() const { return mucToggleFlag; }
	/*-----【指定のトグル状態が有効なら「true」を返す(キーボード)】-----*/
	inline bool GetToggleState(int keyNumber) const { return mucToggleFlag.GetFlag_BitShift(keyNumber); }
	/*【指定のトグル状態が有効なら「true」を返す(キーボード)】*/
	inline bool GetToggleState(KEY_BOARD_TOGGLE keyNumber) const { return mucToggleFlag.GetFlag_BitShift(keyNumber); }
	/*------------------------------------------------------------------*/

private:
	/*キーフラグを設定する(キーボード)*/
	void SetKey_Board();

	/*フラグを現在のキーに反映させる(文字操作系キーボードキー)*/
	inline void SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE type, KEY_BOARD_WORD keyNumber) { mullWordFlags[static_cast<int>(FLAG_TYPE::NOW)].SetFlag(GetAsyncKeyState((int)type) & 0x8000, keyNumber); }
	/*フラグを現在のキーに反映させる(特殊キーボードキー)*/
	inline void SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE type, KEY_BOARD_SPECIAL keyNumber) { mulSpecialFlags[static_cast<int>(FLAG_TYPE::NOW)].SetFlag(GetAsyncKeyState((int)type) & 0x8000, keyNumber); }
	/*フラグを現在のキーに反映させる(テンキーキー　キーボードキー)*/
	inline void SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE type, KEY_BOARD_NUM_PAD keyNumber) { mushNumpadFlags[static_cast<int>(FLAG_TYPE::NOW)].SetFlag(GetAsyncKeyState((int)type) & 0x8000, keyNumber); }


/*----------------------------------------------------------------------------------------------------
* 【マウス】
*/
private:
	// マウスフラグズ(現在の反応している/反応し始めた/反応していた)
	BIT_FLAG<unsigned int> munMouseFlags;

	// マウスのポジション
	POINT mdxCursorPos[static_cast<int>(CURSOR_POSITION_TYPE::MAX)];

	// マウスホイールの回転量
	short mshWheelVolume;

	// マウスホイール取得用メッセージ
	MSG mdxsMsg;

public:
	/*マウスフラグを全取得*/
	inline BIT_FLAG<unsigned int> GetMouseFlags() const { return munMouseFlags; }

	/*-----【指定のフラグが反応しているなら「true」を返す】-----*/
	inline bool GetMouse(int number) const { return munMouseFlags.GetFlag_BitShift(number); }
	/*【指定のフラグが反応しているなら「true」を返す】*/
	inline bool GetMouse(MOUSE_TYPE number) const { return GetMouse(static_cast<int>(number)); }
	/*----------------------------------------------------------*/

	/*-----【指定のフラグが反応し始めたなら「true」を返す】-----*/
	inline bool GetDownMouse(int number) const { return munMouseFlags.GetFlag_BitShift(number + static_cast<int>(MOUSE_TYPE::DOWN_MIN)); }
	/*【指定のフラグが反応し始めたなら「true」を返す】*/
	inline bool GetDownMouse(MOUSE_TYPE number) const { return GetDownMouse(static_cast<int>(number)); }
	/*----------------------------------------------------------*/

	/*-----【指定のフラグが反応していたなら「true」を返す】-----*/
	inline bool GetUpMouse(int number) const { return munMouseFlags.GetFlag_BitShift(number + static_cast<int>(MOUSE_TYPE::UP_MIN)); }
	/*【指定のフラグが反応していたなら「true」を返す】*/
	inline bool GetUpMouse(MOUSE_TYPE number) const { return GetUpMouse(static_cast<int>(number)); }
	/*----------------------------------------------------------*/

	/*指定タイミングのカーソルポジション取得*/
	POINT GetCursorPosition(int number) { return mdxCursorPos[number]; }
	/*指定タイミングのカーソルポジション取得*/
	POINT GetCursorPosition(CURSOR_POSITION_TYPE number) { return mdxCursorPos[static_cast<int>(number)]; }

	/*マウスホイール回転取得(他の入力があるまで反応し続ける(キーボードも含めた))*/
	inline short GetWheelVolume() const { return mshWheelVolume; }

private:
	/*キーフラグ設定(マウス)*/
	void SetKey_Mouse();
	/*マウスフラグを設定*/
	void SetMouseFlag(bool flag, MOUSE_TYPE number);
};