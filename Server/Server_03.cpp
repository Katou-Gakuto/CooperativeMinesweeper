#include <iostream>
#include <string>
#include <sstream>
#include <winsock2.h>
#include <windows.h>
#pragma comment(lib, "ws2_32.lib")

// 【おまじない】Windowsコンソールで色(ANSI)を使えるようにする
void EnableANSI() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

int main() {
    EnableANSI(); // 色付き文字の有効化

    // ==========================================
    // 【おまじない】通信の準備 
    // ==========================================
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 0), &wsaData);
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(50000); // 50000番ポートで待つ
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr*)&server, sizeof(server));
    listen(serverSocket, 1);

    std::cout << "=== 受信プログラム ===" << std::endl;
    std::cout << "ポート50000番で送信プログラムからの接続を待っています..." << std::endl;

    // 接続を受け入れる (ここで1回ブロックする)
    SOCKET clientSocket = accept(serverSocket, NULL, NULL);
    std::cout << "送信プログラムと繋がりました！" << std::endl;

    // ==========================================
    // 2. メッセージ受信ループ
    // ==========================================
    char buffer[1024];

    while (true) {
        // ★ここが第4回の伏線！データが来るまでプログラム全体が完全にフリーズ（ブロック）する！
        std::cout << ">> (データ受信待ち... ここでプログラムが止まっています)" << std::endl;

        memset(buffer, 0, sizeof(buffer));
        int recvSize = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

        if (recvSize <= 0) {
            std::cout << "送信側が通信を切断しました。" << std::endl;
            break;
        }

        // ==========================================
        // 3. プロトコルのデコード（分解）
        // ==========================================
        std::string rawPacket(buffer);
        std::stringstream ss(rawPacket);
        std::string name, color, message, eof;

        // '|' (パイプ) を目印にして、文字列を切り分ける
        std::getline(ss, name, '|');
        std::getline(ss, color, '|');
        std::getline(ss, message, '|');
        std::getline(ss, eof, '|');

        // ルール通り「EOF」が入っていれば、正しく意味を取り出して表示！
        if (eof == "EOF") {
            // ANSIエスケープシーケンスを使って、指定された色で表示する
            std::cout << "\x1b[" << color << "m"
                << "[" << name << "] " << message
                << "\x1b[0m" << std::endl; // 最後は色をリセット
        }
        else {
            std::cout << "[ERROR] ルール違反の変なデータが届きました: " << rawPacket << std::endl;
        }
    }

    // 後片付け
    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}