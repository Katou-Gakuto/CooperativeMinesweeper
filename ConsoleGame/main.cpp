#include <iostream>
#include <string>
#include <thread>   // 分身の術に必要！
#include <iomanip>

#include "MineSweeper.h"

// ※ソケットの初期化、Connect(), Send(), Receive() 関数は
// こくちゃん特製通信ライブラリが用意されている前提だよ！
#include "winsock_wrapper.h"
#include "../XML_Excel/XmlArrange.h"

// ==========================================
// 分身（サブスレッド）が担当する「受信専用」の関数
// ==========================================
//void ReceiveTask() {
//    while (true) {
//        // ここで相手からのデータをずっと待つ（ブロックする）
//        std::string msg = Receive();
//
//        if (msg.empty()) break; // 切断されたらループを抜ける
//
//        // "\r" を使って入力中の文字を一旦消し、受信内容を描画してカーソルを戻す小技
//        std::cout << "\r[相手] " << msg << "\n> " << std::flush;
//    }
//}

// ==========================================
// メイン処理（自分）は「送信専用」に徹する！
// ==========================================
int main() {
    //for (int i = 0; i < 16; i++) {
    //    for (int j = 0; j < 16; j++) {
    //        printf("\x1b[38;5;%dm %03d \x1b[0m", i * 16 + j, i * 16 + j);
    //    }
    //    printf("\n");
    //}
    //for (int i = 0; i < 16; i++) {
    //    for (int j = 0; j < 16; j++) {
    //        printf("\x1b[48;5;%dm %03d \x1b[0m", i * 16 + j, i * 16 + j);
    //    }
    //    printf("\n");
    //}
    ////return 0;
#ifdef _DEBUG
    // Excel用XMLファイルを生成
    XmlArrange* pXmlArrange = new XmlArrange();
    pXmlArrange->Arrange();
    delete pXmlArrange;
#endif

    MineSweeper *mineSweeper = new MineSweeper();
    
    //std::cout << "通信相手を待っています...\n";
    //mineSweeper->StartCommunication();
    //Connect(); // 相手と繋がるまで待つ
    //std::cout << "接続成功！チャット開始！\n\n";

    // ✨ ここが魔法の瞬間！分身を生み出し、ReceiveTask を任せる
    //std::thread sub_thread(ReceiveTask);

    // 自分（メイン処理）は入力と送信の無限ループ
    while (mineSweeper->GetGameLoopFlag()) {
        
        if (mineSweeper->GameProcessIsConfirmation())
        {
            mineSweeper->Update();

            mineSweeper->Draw();
        }

        //std::string my_msg;
        //std::cout << "> ";
        //std::getline(std::cin, my_msg); // キー入力を待つ（ブロックする）

        //if (my_msg == "/exit") {
        //    break; // /exit と打たれたら終わる

        //}


        //{
        //    size_t pos = 0;

        //    while ((pos = my_msg.find("\\x1b", pos)) != std::string::npos)
        //    {
        //        my_msg.replace(pos, 4, "\x1b");
        //        pos += 1;
        //    }
        //}

        //Send(my_msg); // 相手に送る
    }

    // 後片付け（分身が仕事を終えるのを待つ）
    // ※今回は強制終了させるためdetach()を使うか、フラグで安全にjoin()するかは課題！
    //sub_thread.detach();

    
    mineSweeper->Finalize();

    return 0;
}
