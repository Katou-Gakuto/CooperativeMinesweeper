#pragma once
#include "TimeData.h"

// プレイヤー種類
enum PLAYER_TYPE
{
	MY_PLAYER = 0,
	COMMUNICATION_PLAYER,
	PLAYER_MAX
};

// 疑いエスケープシーケンス種類
enum SUSPICION_ESCAPE_SEQUENCE_TYPE
{
	SUSPICION_ESCAPE_SEQUENCE_0 = 0,
	SUSPICION_ESCAPE_SEQUENCE_1,
	SUSPICION_ESCAPE_SEQUENCE_2,
	SUSPICION_ESCAPE_SEQUENCE_3,
	SUSPICION_ESCAPE_SEQUENCE_4,
	SUSPICION_ESCAPE_SEQUENCE_5,
	SUSPICION_ESCAPE_SEQUENCE_6,
	SUSPICION_ESCAPE_SEQUENCE_7,
	SUSPICION_ESCAPE_SEQUENCE_8,
	SUSPICION_ESCAPE_SEQUENCE_9,
	SUSPICION_ESCAPE_SEQUENCE_MAX,

	COMMUNICATION_SUSPICION_ESCAPE_SEQUENCE_0 = SUSPICION_ESCAPE_SEQUENCE_TYPE::SUSPICION_ESCAPE_SEQUENCE_MAX,
	COMMUNICATION_SUSPICION_ESCAPE_SEQUENCE_1,
	COMMUNICATION_SUSPICION_ESCAPE_SEQUENCE_2,
	COMMUNICATION_SUSPICION_ESCAPE_SEQUENCE_3,
	COMMUNICATION_SUSPICION_ESCAPE_SEQUENCE_4,
	COMMUNICATION_SUSPICION_ESCAPE_SEQUENCE_5,
	COMMUNICATION_SUSPICION_ESCAPE_SEQUENCE_6,
	COMMUNICATION_SUSPICION_ESCAPE_SEQUENCE_7,
	COMMUNICATION_SUSPICION_ESCAPE_SEQUENCE_8,
	COMMUNICATION_SUSPICION_ESCAPE_SEQUENCE_9,
	COMMUNICATION_SUSPICION_ESCAPE_SEQUENCE_MAX
};

// ゲーム状態
enum class GAME_STATE
{
	IN_COMMUNICATING,		// 通信中
	GAME_SETTING,			// ゲーム設定
	GAME_LOOP,				// ゲームループ
	GAME_OVER_EXPLOSION,	// ゲームオーバー(爆発中)
	RESULT,					// リザルト
};

// 描画種類
enum class DRAW_TYPE
{
	ALL_DRAW = 0,
	MY_DRAW,
	COMMUNICATION_DRAW,
};

// セル状態
enum class CELL_STATE : char
{
	OPEN = 0,			// 開く
	CLOSE,				// 閉じる
	FLAG_INSTALLATION,	// 旗設置
	EXPLOSION,			// 爆発
};

// セル処理種類
enum class CELL_PROCESS_TYPE
{
	NONE = 0,			// 無し
	OPEN,				// 開く
	FLAG_INSTALLATION,	// 旗

	SUSPICION_1,		// 疑う1
	SUSPICION_2,		// 疑う2
	SUSPICION_3,		// 疑う3
	SUSPICION_4,		// 疑う4
	SUSPICION_5,		// 疑う5
	SUSPICION_6,		// 疑う6
	SUSPICION_7,		// 疑う7
	SUSPICION_8,		// 疑う8
	SUSPICION_9,		// 疑う9
	SUSPICION_0,		// 疑う0
};

// ベクトル
struct VECTOR_2
{
	int x;
	int y;
	
	constexpr VECTOR_2()
	: x(0)
	, y(0)
	{
	}

	constexpr VECTOR_2(int X, int Y)
	: x(X)
	, y(Y)
	{
	}


	VECTOR_2 operator+(VECTOR_2 src)
	{
		VECTOR_2 vec;
		vec.x = this->x + src.x;
		vec.y = this->y + src.y;
		return vec;
	}
	VECTOR_2& operator+=(VECTOR_2 src)
	{
		this->x += src.x;
		this->y += src.y;
		return *this;
	}

	VECTOR_2 operator-(VECTOR_2 src)
	{
		VECTOR_2 vec;
		vec.x = this->x - src.x;
		vec.y = this->y - src.y;
		return vec;
	}
	VECTOR_2& operator-=(VECTOR_2 src)
	{
		this->x -= src.x;
		this->y -= src.y;
		return *this;
	}

	VECTOR_2 operator*(VECTOR_2 src)
	{
		VECTOR_2 vec;
		vec.x = this->x * src.x;
		vec.y = this->y * src.y;
		return vec;
	}
	VECTOR_2& operator*=(VECTOR_2 src)
	{
		this->x *= src.x;
		this->y *= src.y;
		return *this;
	}

	VECTOR_2 operator/(VECTOR_2 src)
	{
		VECTOR_2 vec;
		vec.x = this->x / src.x;
		vec.y = this->y / src.y;
		return vec;
	}
	VECTOR_2& operator/=(VECTOR_2 src)
	{
		this->x /= src.x;
		this->y /= src.y;
		return *this;
	}

	bool operator!=(VECTOR_2 src)
	{
		return ((this->x != src.x) || (this->y != src.y));
	}
	bool operator==(VECTOR_2 src)
	{
		return ((this->x == src.x) && (this->y == src.y));
	}

	bool operator!=(int src)
	{
		return ((this->x != src) || (this->y != src));
	}
	bool operator==(int src)
	{
		return ((this->x == src) && (this->y == src));
	}
};

// 一セルの情報
struct ONE_CELL_DATA
{
	CELL_STATE cellState;			// セル状態

	unsigned int surroundingBombNumber;	// 周囲の爆弾数

	unsigned int explosionDesignNumber;	// 爆発絵柄のナンバー

	TIME_DATA preExplosionDesignTime;	// 前の爆発絵柄変更時間

	char escapeSequenceStringIndex;	// エスケープシーケンス文字列の添え字

	bool cellDataChangeFlag;	// セル情報変更フラグ
	bool bombFlag;				// 爆弾フラグ
	bool drawNumberFlag;		// 数字描画フラグ

	ONE_CELL_DATA()
	: cellState(CELL_STATE::CLOSE)
	, surroundingBombNumber(0)
	, explosionDesignNumber(0)
	, preExplosionDesignTime(TIME_DATA())
	, escapeSequenceStringIndex(-1)
	, cellDataChangeFlag(true)
	, bombFlag(false)
	, drawNumberFlag(true)//false)
	{
	}
};

// ゲームルール
struct GAME_RULE
{
	VECTOR_2 fieldSize;	// フィールドの大きさ
	VECTOR_2 startPos;	// 開始地点
	VECTOR_2 preSelectStartPos;	// 前の選択している開始地点

	unsigned int openPossibleCellNumber;

	GAME_RULE() = default;

	GAME_RULE(VECTOR_2 FieldSize)
	: fieldSize(FieldSize)
	, startPos(VECTOR_2())
	, preSelectStartPos(VECTOR_2())
	, openPossibleCellNumber(0u)
	{
	}
};

// プレイヤーデータ
struct PLAYER_DATA
{
	VECTOR_2 selectPos;				// 選択ポジション
	VECTOR_2 preSelectPos;			// 前の選択ポジション

	unsigned char selectNumber;		// 選択数
	unsigned char preSelectNumber;	// 前の選択数

	bool playerFlag;

	PLAYER_DATA()
	: selectPos(VECTOR_2())
	, preSelectPos(VECTOR_2(-1, -1))
	, selectNumber(0u)
	, preSelectNumber(0u)
	, playerFlag(false)
	{
	}
};