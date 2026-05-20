////
////#include <iostream>
////
////int main()
////{
////    int* p;
////    int** pP;
////    pP = (int**)malloc(sizeof(int*) * 4);
////    p = (int*)malloc(2 * sizeof(int));
////    *(p + 0) = 6;
////    *(p + 1) = 159;
////    *(pP + 0) = p;
////    p = (int*)malloc(4 * sizeof(int));
////    *(p + 0) = 238;
////    *(p + 1) = 49;
////    *(p + 2) = 5932;
////    *(p + 3) = 54325;
////    *(pP + 1) = p;
////    p = (int*)malloc(2 * sizeof(int));
////    *(p + 0) = 3883;
////    *(p + 1) = 999;
////    *(pP + 2) = p;
////    p = (int*)malloc(5 * sizeof(int));
////    *(p + 0) = 88;
////    *(p + 1) = 1;
////    *(p + 2) = 321;
////    *(p + 3) = 531;
////    *(p + 4) = 82345;
////    *(pP + 3) = p;
////
////    for (int i = 0; i < 4; i++)
////    {
////        printf("%d\n", pP[i][0]);
////    }
////
////    for (int i = 0; i < 4; i++)
////    {
////        free(pP[i]);
////    }
////    free(pP);
////
////    return 0;
////}
//
//
///*-------------------------------------------------------------------------------------------*/
///*【    デバッグ用にテキストを外部に出力する    　　　　　　　　　　　　　　　　　　　　　 】*/
///*【    「SaveText」でファイルに出力していく     　　　　　　　　　　　　　　　　　　　　　】*/
///*【    共通で基本ファイルに出力で追加で別のファイルに保存できる 　　　　　　　　　　　　　】*/
///*【    以下は見本(初期設定は初期化時に呼ぶ　テキスト出力は出力したい文字列を適時入力)     】*/
///*-------------------------------------------------------------------------------------------*/
//#ifdef _DEBUG
//#include "DebugLogs/DebugLog.h"
//#endif
//
//int main()
//{
////【初期設定】
//#ifdef _DEBUG
//    // デバッグ初期化
//    DEBUG::DebugInitialization(true/*デバッグファイルを生成するフラグ*/);
//	
//    // デバッグテキストの出力先を新しいファイルにする
//    {
//        // 基本出力ファイルを新しいファイルにする
//        DEBUG::DebugCreateLogFileName();
//
//        // 基本ファイル出力時追加出力設定
//        DEBUG::DebugLogAddData(DEBUG::DEBUG_PROCESS_TYPE::FUNCTION_CALL);
//        DEBUG::DebugLogAddData(DEBUG::DEBUG_PROCESS_TYPE::TIME);
// 
//        // 追加出力ファイル設定
//        {
//            // 出力先ファイル情報追加
//            DEBUG::DebugCreateLogFileName(DEBUG::DEBUG_MAP_TYPE::DEBUG_SCENE_TITLE/*【タグ】*/, "_title"/*【追加ファイル名】*/);
//            // 追加ファイル出力時追加出力設定
//            DEBUG::DebugLogAddData(DEBUG::DEBUG_PROCESS_TYPE::ALL_FILE_OUTPUT/*【追加出力設定】*/, DEBUG::DEBUG_MAP_TYPE::DEBUG_SCENE_TITLE/*【タグ】*/);
//            
//        }
//
//        // 追加出力ファイル設定
//        {
//            DEBUG::DebugCreateLogFileName(DEBUG::DEBUG_MAP_TYPE::DEBUG_EFFECT, "_effect");
//            DEBUG::DebugLogAddData(DEBUG::DEBUG_PROCESS_TYPE::FUNCTION_CALL, DEBUG::DEBUG_MAP_TYPE::DEBUG_EFFECT);
//            DEBUG::DebugLogAddData(DEBUG::DEBUG_PROCESS_TYPE::TIME, DEBUG::DEBUG_MAP_TYPE::DEBUG_EFFECT);
//        }
//    }
//#endif
//
// 
// 
////【テキスト出力】 
//#ifdef _DEBUG
//    // 基本ファイルにのみ出力
//    DEBUG::SaveText("個々の文字が保存される\n");
//    // 基本ファイルと_effect付きファイルに出力
//    DEBUG::SaveText("追加のファイルに保存できる\n", DEBUG::DEBUG_MAP_TYPE::DEBUG_EFFECT);
//#endif
//	
//    return 0;
//}

// 実習用サンプルコード（main.cpp）
#include <iostream>
#include <thread>
#include <mutex>

int shared_counter = 0; // ホワイトボード（共有変数）
std::mutex mtx;         // 入室用の鍵（Mutex）

// ❌ ルール無視モード（鍵を使わずにマイペンで直接書き込む）
void countUpUnsafe() {
    for (int i = 0; i < 100000; ++i) {
        shared_counter++; // 💥ここで衝突発生！
    }
}

// ✅ 安全モード（鍵を持っている人だけが書き込める）
void countUpSafe() {
    for (int i = 0; i < 100000; ++i) {
        mtx.lock();       // 鍵置き場から鍵を取る（無い場合は待機！）
        shared_counter++; // 🔑安全に書き込み
        mtx.unlock();     // 鍵を返す

        // ※実戦では std::lock_guard<std::mutex> lock(mtx); を使うと便利だよ！
    }
}

int main() {
    std::cout << "処理を開始します..." << std::endl;

    // 💡 実習ミッション：
    // まずは「countUpUnsafe」で実行して、最終結果が200000にならない事を確認しよう。
    // その後、両方を「countUpSafe」に書き換えて、正しく200000になるか試してみよう！

    std::thread t1(countUpSafe); // 🤖 分身Aスタート
    std::thread t2(countUpSafe); // 👽 分身Bスタート

    t1.join(); // 分身Aの作業終了を待つ
    t2.join(); // 分身Bの作業終了を待つ

    std::cout << "最終結果: " << shared_counter << std::endl;
    return 0;
}