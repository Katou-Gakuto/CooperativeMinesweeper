#pragma once

// ゲーム状態
enum class GAME_STATE
{
	IN_COMMUNICATING,		// 通信中
	GAME_SETTING,			// ゲーム設定
	GAME_LOOP,				// ゲームループ
	GAME_OVER_EXPLOSION,	// ゲームオーバー(爆発中)
	RESULT,					// リザルト
};

// セル状態
enum class CELL_STATE
{
	OPEN = 0,			// 開く
	CLOSE,				// 閉じる
	FLAG_INSTALLATION,	// 旗設置
	EXPLOSION,			// 爆発
};

// ベクトル
struct VECTOR_2
{
	int x;
	int y;
	
	VECTOR_2()
	: x(0)
	, y(0)
	{
	}

	VECTOR_2(int X, int Y)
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
};

// 一セルの情報
struct ONE_CELL_DATA
{
	CELL_STATE cellState;	// セル状態

	bool bombFlag;	// 爆弾フラグ
	bool drawNumberFlag;	// 数字描画フラグ

	unsigned int surroundingBombNumber;	// 周囲の爆弾数

	unsigned int explosionDesignNumber;	// 爆発絵柄のナンバー

	ONE_CELL_DATA()
	: bombFlag(false)
	, drawNumberFlag(false)
	, cellState(CELL_STATE::CLOSE)
	, surroundingBombNumber(0)
	, explosionDesignNumber(0)
	{
	}
};

// 通信用一セルの情報
struct COMMUNICATION_ONE_CELL_DATA
{
	VECTOR_2 dataPos;	// 情報の座標
	ONE_CELL_DATA oneGridData;	// 一セルの情報
};