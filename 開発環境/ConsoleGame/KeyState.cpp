#include <Windows.h>
#include <Xinput.h>
//#include <winuser.h>

#include <iostream>

#include "KeyStateData.h"
#include "KeyState.h"

#pragma comment(lib, "Xinput.lib")

KeyState::KeyState()
: mshWheelVolume(0)
, mucToggleFlag(BIT_FLAG<unsigned char>())
{
	mdxsMsg = {0};

	// マインスイーパー
	memset(mulMineSweeperFlags, 0, sizeof(BIT_FLAG<unsigned char>) * (int)FLAG_TYPE::MAX);

	// キーフラグ(キーボード)
	memset(mullWordFlags, 0, sizeof(BIT_FLAG<unsigned long long>) * (int)FLAG_TYPE::MAX);
	memset(mulSpecialFlags, 0, sizeof(BIT_FLAG<unsigned long>) * (int)FLAG_TYPE::MAX);
	memset(mushNumpadFlags, 0, sizeof(BIT_FLAG<unsigned short>) * (int)FLAG_TYPE::MAX);

	// キーフラグ(マウス)
	munMouseFlags.Init();

	for (int i = 0; i < (int)CURSOR_POSITION_TYPE::MAX; i++)
	{
		mdxCursorPos[i].x = 0;
		mdxCursorPos[i].y = 0;
	}
}
KeyState::~KeyState()
{
}

// 更新
void KeyState::Update()
{
	// キー設定
	SetKey();

	// すべてのキーを設定した後に使用
	SetKey_MineSweeper();
}

// キーフラグを設定
void KeyState::SetKey()
{
	// 【キーボード】
	SetKey_Board();


	//【マウス】
	SetKey_Mouse();
}


/*----------------------------------------------------------------------------------------------------
* 【マインスイーパー用】
*/
// マインスイーパーで使用するキーを設定
void KeyState::SetKey_MineSweeper()
{
	// 一つ前の状態を保存
	unsigned long long prevMineSweeperFlags = mulMineSweeperFlags[(int)FLAG_TYPE::NOW];
	mulMineSweeperFlags[(int)FLAG_TYPE::NOW] = 0;

	// now設定
	{
		// セル移動
		{
			// 上
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::W)           ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::UP);
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::ARROW_UP)    ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::UP);

			// 下
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::S)           ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::DOWN);
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::ARROW_DOWN)  ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::DOWN);

			// 左
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::A)           ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::LEFT);
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::ARROW_LEFT)  ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::LEFT);

			// 右
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::D)           ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::RIGHT);
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::ARROW_RIGHT) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::RIGHT);

			// 移動(どれか)
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= (((mulMineSweeperFlags[(int)FLAG_TYPE::NOW].GetNumber(0xf, KEY_MINE_SWEEPER_TYPE::UP) != 0) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::MOVE);
		}

		// セル処理キー
		{
			// 開ける
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::H) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::OPEN);

			// 旗
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::F) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::FLAG);

			// 疑う
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::_1) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::SUSPICION_1);
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::_2) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::SUSPICION_2);
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::_3) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::SUSPICION_3);
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::_4) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::SUSPICION_4);
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::_5) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::SUSPICION_5);
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::_6) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::SUSPICION_6);
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::_7) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::SUSPICION_7);
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::_8) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::SUSPICION_8);
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::_9) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::SUSPICION_9);
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetWordKey_Board(KEY_BOARD_WORD::_0) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::SUSPICION_0);
			
			// 疑う(どれか)
			mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= (((mulMineSweeperFlags[(int)FLAG_TYPE::NOW].GetNumber(0x3ff, KEY_MINE_SWEEPER_TYPE::SUSPICION_1) != 0) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::SUSPICION);
		}

		// 画面リセット
		mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= (((GetWordKey_Board(KEY_BOARD_WORD::R) && GetSpecialKey_Board(KEY_BOARD_SPECIAL::CTRL_LEFT_AND_RIGHT)) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::SCREEN_RESET);
		
		// ゲーム開始
		mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= (((GetWordKey_Board(KEY_BOARD_WORD::Q) && GetWordKey_Board(KEY_BOARD_WORD::P)) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::GAME_START);

		// 決定
		mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetSpecialKey_Board(KEY_BOARD_SPECIAL::ENTER) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::DECISION);

		// マインスイーパーフィールドサイズ変更キー
		mulMineSweeperFlags[(int)FLAG_TYPE::NOW].flags |= ((GetSpecialKey_Board(KEY_BOARD_SPECIAL::ALT_LEFT_AND_RIGHT) ? 1u : 0u) << (int)KEY_MINE_SWEEPER_TYPE::SIZE_CHANGE);
	}

	// downとupを設定
	{
		mulMineSweeperFlags[(int)FLAG_TYPE::DOWN] = ((~prevMineSweeperFlags) & mulMineSweeperFlags[(int)FLAG_TYPE::NOW]);
		mulMineSweeperFlags[(int)FLAG_TYPE::UP] = (prevMineSweeperFlags & (~mulMineSweeperFlags[(int)FLAG_TYPE::NOW]));
	}
}


/*----------------------------------------------------------------------------------------------------
* 【キーボード】
*/
//キーフラグを設定する(キーボード)
void KeyState::SetKey_Board()
{
	// 一つ前の状態を保存
	unsigned long long prevWordFlags = mullWordFlags[(int)FLAG_TYPE::NOW];
	mullWordFlags[(int)FLAG_TYPE::NOW] = 0;
	unsigned long prevSpecialFlags = mulSpecialFlags[(int)FLAG_TYPE::NOW];
	mulSpecialFlags[(int)FLAG_TYPE::NOW] = 0;
	unsigned short prevNumpadFlags = mushNumpadFlags[(int)FLAG_TYPE::NOW];
	mushNumpadFlags[(int)FLAG_TYPE::NOW] = 0;

	// 取得
	{
		// 文字操作系キーフラグ
		{
			// 数字キー
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::_0, KEY_BOARD_WORD::_0);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::_1, KEY_BOARD_WORD::_1);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::_2, KEY_BOARD_WORD::_2);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::_3, KEY_BOARD_WORD::_3);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::_4, KEY_BOARD_WORD::_4);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::_5, KEY_BOARD_WORD::_5);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::_6, KEY_BOARD_WORD::_6);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::_7, KEY_BOARD_WORD::_7);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::_8, KEY_BOARD_WORD::_8);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::_9, KEY_BOARD_WORD::_9);

			// 文字キー
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::A, KEY_BOARD_WORD::A);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::B, KEY_BOARD_WORD::B);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::C, KEY_BOARD_WORD::C);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::D, KEY_BOARD_WORD::D);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::E, KEY_BOARD_WORD::E);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::F, KEY_BOARD_WORD::F);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::G, KEY_BOARD_WORD::G);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::H, KEY_BOARD_WORD::H);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::I, KEY_BOARD_WORD::I);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::J, KEY_BOARD_WORD::J);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::K, KEY_BOARD_WORD::K);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::L, KEY_BOARD_WORD::L);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::M, KEY_BOARD_WORD::M);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::N, KEY_BOARD_WORD::N);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::O, KEY_BOARD_WORD::O);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::P, KEY_BOARD_WORD::P);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::Q, KEY_BOARD_WORD::Q);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::R, KEY_BOARD_WORD::R);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::S, KEY_BOARD_WORD::S);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::T, KEY_BOARD_WORD::T);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::U, KEY_BOARD_WORD::U);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::V, KEY_BOARD_WORD::V);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::W, KEY_BOARD_WORD::W);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::X, KEY_BOARD_WORD::X);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::Y, KEY_BOARD_WORD::Y);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::Z, KEY_BOARD_WORD::Z);

			// 記号文字
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::COLON               , KEY_BOARD_WORD::COLON);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::SENI_COLON          , KEY_BOARD_WORD::SENI_COLON);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::COMMA               , KEY_BOARD_WORD::COMMA);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::HYPHEN              , KEY_BOARD_WORD::HYPHEN);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::PERIOD              , KEY_BOARD_WORD::PERIOD);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::SLASH               , KEY_BOARD_WORD::SLASH);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::AT_SIGN             , KEY_BOARD_WORD::AT_SIGN);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::SQUARE_BRACKET      , KEY_BOARD_WORD::SQUARE_BRACKET);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::YEN_SIGN            , KEY_BOARD_WORD::YEN_SIGN);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::SQUARE_BRACKET_CLOSE, KEY_BOARD_WORD::SQUARE_BRACKET_CLOSE);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::CARET               , KEY_BOARD_WORD::CARET);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::BACK_SLASH          , KEY_BOARD_WORD::BACK_SLASH);

			// 移動キー
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::PG_UP      , KEY_BOARD_WORD::PG_UP);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::PG_DN      , KEY_BOARD_WORD::PG_DN);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::END        , KEY_BOARD_WORD::END);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::HOME       , KEY_BOARD_WORD::HOME);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::ARROW_LEFT , KEY_BOARD_WORD::ARROW_LEFT);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::ARROW_UP   , KEY_BOARD_WORD::ARROW_UP);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::ARROW_RIGHT, KEY_BOARD_WORD::ARROW_RIGHT);
			SetNowWordKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::ARROW_DOWN , KEY_BOARD_WORD::ARROW_DOWN);
		}

		// 特殊
		{
			// 特殊キー
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::BACK_SPACE     , KEY_BOARD_SPECIAL::BACK_SPACE);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::TAB            , KEY_BOARD_SPECIAL::TAB);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::ENTER          , KEY_BOARD_SPECIAL::ENTER);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::SPACE          , KEY_BOARD_SPECIAL::SPACE);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::INSERT         , KEY_BOARD_SPECIAL::INSERT);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::_DELETE        , KEY_BOARD_SPECIAL::_DELETE);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::APPLICATION_KEY, KEY_BOARD_SPECIAL::APPLICATION_KEY);

			// 修飾キー
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::SHIFT_LEFT_AND_RIGHT, KEY_BOARD_SPECIAL::SHIFT_LEFT_AND_RIGHT);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::SHIFT_LEFT          , KEY_BOARD_SPECIAL::SHIFT_LEFT);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::SHIFT_RIGHT         , KEY_BOARD_SPECIAL::SHIFT_RIGHT);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::CTRL_LEFT_AND_RIGHT , KEY_BOARD_SPECIAL::CTRL_LEFT_AND_RIGHT);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::CTRL_LEFT           , KEY_BOARD_SPECIAL::CTRL_LEFT);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::CTRL_RIGHT          , KEY_BOARD_SPECIAL::CTRL_RIGHT);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::ALT_LEFT_AND_RIGHT  , KEY_BOARD_SPECIAL::ALT_LEFT_AND_RIGHT);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::ALT_LEFT            , KEY_BOARD_SPECIAL::ALT_LEFT);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::ALT_RIGHT           , KEY_BOARD_SPECIAL::ALT_RIGHT);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::ESC                 , KEY_BOARD_SPECIAL::ESC);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::WINDOWS             , KEY_BOARD_SPECIAL::WINDOWS);

			// 半角・全角
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::HALF_WIDTH, KEY_BOARD_SPECIAL::HALF_WIDTH);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::FULL_WIDTH, KEY_BOARD_SPECIAL::FULL_WIDTH);


			// F数字
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::F1 , KEY_BOARD_SPECIAL::F1);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::F2 , KEY_BOARD_SPECIAL::F2);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::F3 , KEY_BOARD_SPECIAL::F3);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::F4 , KEY_BOARD_SPECIAL::F4);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::F5 , KEY_BOARD_SPECIAL::F5);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::F6 , KEY_BOARD_SPECIAL::F6);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::F7 , KEY_BOARD_SPECIAL::F7);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::F8 , KEY_BOARD_SPECIAL::F8);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::F9 , KEY_BOARD_SPECIAL::F9);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::F10, KEY_BOARD_SPECIAL::F10);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::F11, KEY_BOARD_SPECIAL::F11);
			SetNowSpecialKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::F12, KEY_BOARD_SPECIAL::F12);
		}

		// テンキー
		{
			// NumLockトグルキー
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUM_LOCK, KEY_BOARD_NUM_PAD::NUM_LOCK);

			// NumPad
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_0_NUM_ON , KEY_BOARD_NUM_PAD::NUMPAD_0_NUM_ON);
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_1_NUM_ON , KEY_BOARD_NUM_PAD::NUMPAD_1_NUM_ON);
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_2_NUM_ON , KEY_BOARD_NUM_PAD::NUMPAD_2_NUM_ON);
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_3_NUM_ON , KEY_BOARD_NUM_PAD::NUMPAD_3_NUM_ON);
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_4_NUM_ON , KEY_BOARD_NUM_PAD::NUMPAD_4_NUM_ON);
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_5_NUM_ON , KEY_BOARD_NUM_PAD::NUMPAD_5_NUM_ON);
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_6_NUM_ON , KEY_BOARD_NUM_PAD::NUMPAD_6_NUM_ON);
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_7_NUM_ON , KEY_BOARD_NUM_PAD::NUMPAD_7_NUM_ON);
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_8_NUM_ON , KEY_BOARD_NUM_PAD::NUMPAD_8_NUM_ON);
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_9_NUM_ON , KEY_BOARD_NUM_PAD::NUMPAD_9_NUM_ON);
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_ASTERISK , KEY_BOARD_NUM_PAD::NUMPAD_ASTERISK);
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_PLUS     , KEY_BOARD_NUM_PAD::NUMPAD_PLUS);
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_MINUS    , KEY_BOARD_NUM_PAD::NUMPAD_MINUS);
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_SLASH    , KEY_BOARD_NUM_PAD::NUMPAD_SLASH);
			SetNowNumpadKey_Board(KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUMPAD_5_NUM_OFF, KEY_BOARD_NUM_PAD::NUMPAD_5_NUM_OFF);
		}

		// トグルキー状態
		{
			mucToggleFlag = 0;
			mucToggleFlag |= (((GetAsyncKeyState((int)KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::NUM_LOCK)    & 0x0001) ? 1 : 0) << (int)KEY_BOARD_TOGGLE::NUM_LOCK);
			mucToggleFlag |= (((GetAsyncKeyState((int)KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::CAPS_LOCK)   & 0x0001) ? 1 : 0) << (int)KEY_BOARD_TOGGLE::CAPS_LOCK);
			mucToggleFlag |= (((GetAsyncKeyState((int)KEY_BOARD_SET_NUMBER::BOARD_KEY_TYPE::SCROLL_LOCK) & 0x0001) ? 1 : 0) << (int)KEY_BOARD_TOGGLE::SCROLL_LOCK);
		}
	}

	// downとupを設定
	{
		mullWordFlags[(int)FLAG_TYPE::DOWN] = ((~prevWordFlags) &   mullWordFlags[(int)FLAG_TYPE::NOW]);
		mullWordFlags[(int)FLAG_TYPE::UP]   = (prevWordFlags    & (~mullWordFlags[(int)FLAG_TYPE::NOW]));

		mulSpecialFlags[(int)FLAG_TYPE::DOWN] = ((~prevSpecialFlags) &   mulSpecialFlags[(int)FLAG_TYPE::NOW]);
		mulSpecialFlags[(int)FLAG_TYPE::UP]   = (prevSpecialFlags    & (~mulSpecialFlags[(int)FLAG_TYPE::NOW]));

		mushNumpadFlags[(int)FLAG_TYPE::DOWN] = ((~prevNumpadFlags) &   mushNumpadFlags[(int)FLAG_TYPE::NOW]);
		mushNumpadFlags[(int)FLAG_TYPE::UP]   = (prevNumpadFlags    & (~mushNumpadFlags[(int)FLAG_TYPE::NOW]));
	}
}

/*----------------------------------------------------------------------------------------------------
* 【マウス】
*/
// キーフラグ設定(マウス)
void KeyState::SetKey_Mouse()
{
	// クリック
	SetMouseFlag(GetAsyncKeyState(VK_LBUTTON) & 0x8000, MOUSE_TYPE::LEFT_BUTTON);
	SetMouseFlag(GetAsyncKeyState(VK_RBUTTON) & 0x8000, MOUSE_TYPE::RIGHT_BUTTON);
	SetMouseFlag(GetAsyncKeyState(VK_MBUTTON) & 0x8000, MOUSE_TYPE::WHEEL_BUTTON);

	// カーソル
	POINT cursorPos;
	if (GetCursorPos(&cursorPos))
	{
		bool startPosFlag = false;

		if (mdxCursorPos[(int)CURSOR_POSITION_TYPE::NOW].x == cursorPos.x &&
			mdxCursorPos[(int)CURSOR_POSITION_TYPE::NOW].y == cursorPos.y)
		{
			startPosFlag = true;
		}
		else
		{
			POINT moveVecs[2];
			moveVecs[0].x = mdxCursorPos[(int)CURSOR_POSITION_TYPE::PREV].x - mdxCursorPos[(int)CURSOR_POSITION_TYPE::NOW].x;
			moveVecs[0].y = mdxCursorPos[(int)CURSOR_POSITION_TYPE::PREV].y - mdxCursorPos[(int)CURSOR_POSITION_TYPE::NOW].y;
			moveVecs[1].x = mdxCursorPos[(int)CURSOR_POSITION_TYPE::NOW].x - cursorPos.x;
			moveVecs[1].y = mdxCursorPos[(int)CURSOR_POSITION_TYPE::NOW].y - cursorPos.y;

			if ((moveVecs[0].x > 0) != (moveVecs[1].x > 0) ||
				(moveVecs[0].y > 0) != (moveVecs[1].y > 0))
			{
				startPosFlag = true;
			}
			else if ((moveVecs[0].x > moveVecs[0].y) != (moveVecs[1].x > moveVecs[1].y))
			{
				startPosFlag = true;
			}

		}

		mdxCursorPos[(int)CURSOR_POSITION_TYPE::PREV] = mdxCursorPos[(int)CURSOR_POSITION_TYPE::NOW];
		mdxCursorPos[(int)CURSOR_POSITION_TYPE::NOW].x = cursorPos.x;
		mdxCursorPos[(int)CURSOR_POSITION_TYPE::NOW].y = cursorPos.y;

		if (startPosFlag)
		{
			mdxCursorPos[(int)CURSOR_POSITION_TYPE::START] = mdxCursorPos[(int)CURSOR_POSITION_TYPE::NOW];
		}

		if (cursorPos.x > mdxCursorPos[(int)CURSOR_POSITION_TYPE::PREV].x)
		{
			SetMouseFlag(true, MOUSE_TYPE::MOVE_RIGHT);
			SetMouseFlag(false, MOUSE_TYPE::MOVE_LEFT);
		}
		else if (cursorPos.x < mdxCursorPos[(int)CURSOR_POSITION_TYPE::PREV].x)
		{
			SetMouseFlag(false, MOUSE_TYPE::MOVE_RIGHT);
			SetMouseFlag(true, MOUSE_TYPE::MOVE_LEFT);
		}
		else
		{
			SetMouseFlag(false, MOUSE_TYPE::MOVE_RIGHT);
			SetMouseFlag(false, MOUSE_TYPE::MOVE_LEFT);
		}

		if (cursorPos.y > mdxCursorPos[(int)CURSOR_POSITION_TYPE::PREV].y)
		{
			SetMouseFlag(true, MOUSE_TYPE::MOVE_FRONT);
			SetMouseFlag(false, MOUSE_TYPE::MOVE_BACK);
		}
		else if (cursorPos.y < mdxCursorPos[(int)CURSOR_POSITION_TYPE::PREV].y)
		{
			SetMouseFlag(false, MOUSE_TYPE::MOVE_FRONT);
			SetMouseFlag(true, MOUSE_TYPE::MOVE_BACK);
		}
		else
		{
			SetMouseFlag(false, MOUSE_TYPE::MOVE_FRONT);
			SetMouseFlag(false, MOUSE_TYPE::MOVE_BACK);
		}
	}
	else
	{
		SetMouseFlag(false, MOUSE_TYPE::MOVE_RIGHT);
		SetMouseFlag(false, MOUSE_TYPE::MOVE_LEFT);
		SetMouseFlag(false, MOUSE_TYPE::MOVE_FRONT);
		SetMouseFlag(false, MOUSE_TYPE::MOVE_BACK);
	}

	//マウスホイール
	if (WM_MOUSEWHEEL == mdxsMsg.message)
	{
		mshWheelVolume = GET_WHEEL_DELTA_WPARAM(mdxsMsg.wParam);



		if (mshWheelVolume == 0)
		{
			SetMouseFlag(false, MOUSE_TYPE::WHEEL_FRONT);
			SetMouseFlag(false, MOUSE_TYPE::WHEEL_BACK);
		}
		else if (mshWheelVolume > 0)
		{
			SetMouseFlag(false, MOUSE_TYPE::WHEEL_FRONT);
			SetMouseFlag(true, MOUSE_TYPE::WHEEL_BACK);
		}
		else
		{
			SetMouseFlag(true, MOUSE_TYPE::WHEEL_FRONT);
			SetMouseFlag(false, MOUSE_TYPE::WHEEL_BACK);
		}
	}
	else
	{
		mshWheelVolume = 0;
		SetMouseFlag(false, MOUSE_TYPE::WHEEL_FRONT);
		SetMouseFlag(false, MOUSE_TYPE::WHEEL_BACK);
	}
}

// マウスフラグを設定
void KeyState::SetMouseFlag(bool flag, MOUSE_TYPE number)
{
	if (flag)
	{
		munMouseFlags &= ~((unsigned int)1 << ((int)number + (int)MOUSE_TYPE::UP_MIN));

		if ((munMouseFlags & ((unsigned int)1 << (int)number)) != 0)
		{
			munMouseFlags &= ~((unsigned int)1 << ((int)number + (int)MOUSE_TYPE::DOWN_MIN));
		}
		else
		{
			munMouseFlags |= ((unsigned int)1 << ((int)number + (int)MOUSE_TYPE::DOWN_MIN));
		}

		munMouseFlags |= ((unsigned int)1 << (int)number);
	}
	else
	{
		munMouseFlags &= ~((unsigned int)1 << ((int)number + (int)MOUSE_TYPE::DOWN_MIN));

		if ((munMouseFlags & ((unsigned int)1 << (int)number)) != 0)
		{
			munMouseFlags |= ((unsigned int)1 << ((int)number + (int)MOUSE_TYPE::UP_MIN));
		}
		else
		{
			munMouseFlags &= ~((unsigned int)1 << ((int)number + (int)MOUSE_TYPE::UP_MIN));
		}

		munMouseFlags &= ~((unsigned int)1 << (int)number);
	}
}