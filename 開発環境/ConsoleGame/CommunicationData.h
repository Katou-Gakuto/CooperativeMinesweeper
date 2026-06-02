#pragma once
#include "MineSweeperData.h"

/*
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

// 通信種類
enum class COMMUNICATION_TYPE : char
{
	NULL_TYPE = 0,// 例外判定用
	CELL_DATA,					// セル情報
	SELECT_POS,					// 選択ポジション
	GAME_RULE,					// ゲームルール
	GAME_RULE_DETERMINING,		// ゲームルール決定
	DATA_RECEIVING_COMPLETE,	// データ受け取り完了
	GAME_CLEAR,					// ゲームクリア
	GAME_OVER,					// ゲームオーバー
	DISCONNECT,					// 切断
	SELECTION,					// 選択
};

// 通信用一セルの情報
struct COMMUNICATION_ONE_CELL_DATA
{
	ONE_CELL_DATA oneGridData;	// 一セルの情報
	VECTOR_2 dataPos;	// 情報の座標

	COMMUNICATION_ONE_CELL_DATA() = default;

	COMMUNICATION_ONE_CELL_DATA(ONE_CELL_DATA OneCellData, VECTOR_2 CellPos)
	: oneGridData(OneCellData)
	, dataPos(CellPos)
	{
	}
};

// 1通信情報
struct ONE_COMMUNICATION_DATA
{
	COMMUNICATION_TYPE communicationDataType;	// 通信情報種類

	COMMUNICATION_ONE_CELL_DATA oneCellData;	// 一セルの情報

	GAME_RULE gameRule;	// ゲームルール

	VECTOR_2 selectPos;	// 選択ポジション

	int selectNumber;	// 選択数

	ONE_COMMUNICATION_DATA() = default;

	ONE_COMMUNICATION_DATA(COMMUNICATION_TYPE CommunicationDataType)
	: communicationDataType(CommunicationDataType)
	, oneCellData()
	, gameRule()
	, selectPos()
	, selectNumber()
	{
	}

	ONE_COMMUNICATION_DATA(ONE_CELL_DATA CommunicationOneCellData, VECTOR_2 CommunicationCellPos)
	: communicationDataType(COMMUNICATION_TYPE::CELL_DATA)
	, oneCellData(COMMUNICATION_ONE_CELL_DATA(CommunicationOneCellData, CommunicationCellPos))
	, gameRule()
	, selectPos()
	, selectNumber()
	{
	}

	ONE_COMMUNICATION_DATA(GAME_RULE CommunicationGameRuleData)
	: communicationDataType(COMMUNICATION_TYPE::GAME_RULE)
	, oneCellData()
	, gameRule(CommunicationGameRuleData)
	, selectPos()
	, selectNumber()
	{
	}

	ONE_COMMUNICATION_DATA(VECTOR_2 CommunicationSelectPos)
	: communicationDataType(COMMUNICATION_TYPE::SELECT_POS)
	, oneCellData()
	, gameRule()
	, selectPos(CommunicationSelectPos)
	, selectNumber()
	{
	}

	ONE_COMMUNICATION_DATA(int CommunicationSelectNumber)
	: communicationDataType(COMMUNICATION_TYPE::SELECTION)
	, oneCellData()
	, gameRule()
	, selectPos()
	, selectNumber(CommunicationSelectNumber)
	{
	}
};