//// 警告回避のおまじない（初心者向けの実習用）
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
//    std::cout << "=== 待受プログラム（Server） ===" << std::endl;
//
//    // ----------------------------------------------------
//    // 【設定部分】郵便受け（ソケット）の準備
//    // ----------------------------------------------------
//    WSADATA wsaData;
//    WSAStartup(MAKEWORD(2, 2), &wsaData);
//
//    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
//
//    sockaddr_in myAddr;
//    myAddr.sin_family = AF_INET;
//    myAddr.sin_port = htons(50000);
//    myAddr.sin_addr.S_un.S_addr = INADDR_ANY;
//
//    bind(sock, (struct sockaddr*)&myAddr, sizeof(myAddr));
//
//    std::cout << " ポート50000番でデータが来るのを待機中..." << std::endl;
//    std::cout << "（※終了するには送信側から \"quit\" という手紙を送ってください）\n" << std::endl;
//
//    // ----------------------------------------------------
//    // 【受信部分】手紙が来るたびに処理するループ
//    // ----------------------------------------------------
//    while (true) {
//        char buffer[1024] = { 0 }; // 毎回、新しい空箱を用意する
//
//        // recvfromはデータが来るまで「ブロック（停止）」し、来たら次へ進む
//        int recvSize = recvfrom(sock, buffer, sizeof(buffer) - 1, 0, nullptr, nullptr);
//
//        if (recvSize > 0) {
//            std::string receivedMsg(buffer); // 扱いやすいようにC++のstringに変換
//
//            // 終了判定（原始的なプロトコル！）
//            if (receivedMsg == "quit") {
//                std::cout << " \"quit\" を受信しました。待受ループを終了します。" << std::endl;
//                break; // whileループを抜ける
//            }
//
//            // 通常のメッセージ表示
//            std::cout << " 受信: [" << receivedMsg << "]" << std::endl;
//        }
//    }
//
//    // ----------------------------------------------------
//    // 【お片付け】
//    // ----------------------------------------------------
//    closesocket(sock);
//    WSACleanup();
//
//    std::cout << "\nプログラムを終了しました。Enterを押して閉じます...";
//    std::cin.get();
//    return 0;
//}