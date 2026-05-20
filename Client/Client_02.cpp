//// 警告回避のおまじない
//#define _WINSOCK_DEPRECATED_NO_WARNINGS
//
//#include <iostream>
//#include <string>
//#include <winsock2.h>
//
//// Winsockライブラリをリンクする
//#pragma comment(lib, "ws2_32.lib")
//
//int main() {
//    std::cout << "=== 送信プログラム（Client） ===" << std::endl;
//
//    // 1. ネットワーク機能の準備
//    WSADATA wsaData;
//    WSAStartup(MAKEWORD(2, 2), &wsaData);
//
//    // 2. ソケット（手紙を出す人）を作る
//    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
//
//    // 3. 宛先住所（IP）と部屋番号（ポート）を設定
//    sockaddr_in destAddr;
//    destAddr.sin_family = AF_INET;
//    destAddr.sin_port = htons(50000);
//    //destAddr.sin_addr.S_un.S_addr = inet_addr("10.204.6.102");
//    destAddr.sin_addr.S_un.S_addr = inet_addr("127.0.0.1"); // 魔法のループバックアドレス
//
//    // 4. メッセージの送信ループ
//    std::string message;
//    std::cout << "（※ 'quit' と入力すると終了します）\n" << std::endl;
//
//    while (true) {
//        std::cout << " 送信するメッセージを入力: ";
//        std::getline(std::cin, message); // スペースを含む文字列も1行まるごと取得
//
//        // 空の入力（ただのEnter）はスキップ
//        if (message.empty()) {
//            continue;
//        }
//
//        // 5. カプセル化して送信！（宛先情報をくっつけて投げる）
//        sendto(sock, message.c_str(), message.length(), 0, (struct sockaddr*)&destAddr, sizeof(destAddr));
//
//        // 終了判定
//        if (message == "quit") {
//            std::cout << " 'quit' を送信しました。プログラムを終了します。" << std::endl;
//            break; // ループを抜ける
//        }
//
//        std::cout << " パケットを送信しました！\n" << std::endl;
//    }
//
//    // 6. お片付け
//    closesocket(sock);
//    WSACleanup();
//
//    std::cout << "\nEnterを押して閉じます...";
//    std::cin.get();
//    return 0;
//}