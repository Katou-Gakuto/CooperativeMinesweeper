#ifndef WINSOCK_WRAPPER_H
#define WINSOCK_WRAPPER_H

// =========================================================================
// 簡易通信ライブラリ WinsockWrapper (for 第6回 双方向チャット)
// ※学生へ：このファイルの中身は呪文なので、今は読まなくてOK！
//   Connect(), Send(), Receive() の3つの魔法だけを使いこなそう！
// =========================================================================

#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>

// Windows環境専用の通信ライブラリ
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#error "ごめんね、このライブラリはWindows(Visual Studio)専用なんだ！"
#endif

namespace WinsockWrapper {

    // 内部で使用するソケット（共有変数）
    static SOCKET g_Socket = INVALID_SOCKET;
    static bool g_IsServer = false;

    // ---------------------------------------------------------
    // 内部関数：Winsockの初期化
    // ---------------------------------------------------------
    static void InitializeNetwork() {
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            std::cerr << "[SYSTEM ERR] ネットワークの初期化に失敗しました..." << std::endl;
            exit(1);
        }
    }

    // ---------------------------------------------------------
    // 魔法①：Connect (接続する)
    // サーバーとして待つか、クライアントとして繋ぎにいくかを中で自動判定するよ
    // ---------------------------------------------------------
    static bool Connect() {

        InitializeNetwork();

        // ホストかゲスト選択用
        int choice;

        // 未接続フラグ
        bool unconnectedFlag = true;


        do {
            system("cls"); // コンソール画面をクリア
            std::cout << "\x1b[1; 1H";
            std::cout << "------------------------------------------\n";
            std::cout << "1: 部屋を作る (ホストになる)\n";
            std::cout << "2: 友達の部屋に入る (ゲストになる)\n";
            std::cout << "------------------------------------------\n";
            std::cout << "どっちにする？ (1 or 2) > ";


            std::cin >> choice;
            std::cin.ignore(); // 改行バッファをクリア

            if (choice == 1) {
                // =========================================
                // ホスト（サーバー）側の処理
                // =========================================
                g_IsServer = true;
                SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

                sockaddr_in serverAddr;
                serverAddr.sin_family = AF_INET;
                serverAddr.sin_port = htons(12345); // 部屋番号(ポート)は固定
                serverAddr.sin_addr.s_addr = INADDR_ANY;

                bind(listenSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
                listen(listenSocket, 1);

                std::cout << "[システム] 部屋を作りました。友達が来るのを待っています...\n";

                sockaddr_in clientAddr;
                int clientAddrSize = sizeof(clientAddr);
                g_Socket = accept(listenSocket, (sockaddr*)&clientAddr, &clientAddrSize);

                closesocket(listenSocket); // もう他人は入れないようにドアを閉める
                std::cout << "[システム] 友達が部屋に入ってきました！\n";
                unconnectedFlag = false;

            }
            else {
                // =========================================
                // ゲスト（クライアント）側の処理
                // =========================================
                g_IsServer = false;
                std::cout << "友達のIPアドレスを入力してね (例: 10.204.6.102 例: 127.0.0.1) > ";
                std::string ip;
                std::getline(std::cin, ip);

                if (ip == "-1")
                {
                    ip = "127.0.0.1";
                }

                g_Socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

                sockaddr_in serverAddr;
                serverAddr.sin_family = AF_INET;
                serverAddr.sin_port = htons(12345);
                inet_pton(AF_INET, ip.c_str(), &serverAddr.sin_addr);

                std::cout << "[システム] 部屋のドアを叩いています...\n";
                while (connect(g_Socket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
                    // 繋がるまで少し待って再トライ（挫折回避のための配慮）
                    std::this_thread::sleep_for(std::chrono::milliseconds(500));
                    std::cout << ".";
                }
                std::cout << "\n[システム] 部屋に入りました！\n";
                unconnectedFlag = false;
            }
        } while (unconnectedFlag);

        return choice == 1;
    }

    // ---------------------------------------------------------
    // 魔法②：Send (文字列を送る)
    // ---------------------------------------------------------
    static void Send(std::vector<char> message) {
        if (g_Socket == INVALID_SOCKET) return;

        int len = message.size();
        send(g_Socket, (char*)&len, sizeof(int), 0);
        send(g_Socket, message.data(), len, 0);

        //// 文字列の長さを送ってから、本体を送る（データがくっつくのを防ぐ簡易プロトコル）
        //// ※学生には見せない裏側の工夫
        //int len = static_cast<int>(message.length());

        //if (len > 0) {
        //    send(g_Socket, message.c_str(), len, 0);
        //}
    }

    // ---------------------------------------------------------
    // 魔法③：Receive (文字列を受け取る)
    // ※データが来るまでここで「待ち（ブロック）」が発生するよ！
    // ---------------------------------------------------------
    static std::vector<char> Receive() {
        if (g_Socket == INVALID_SOCKET) return std::vector<char>();

        int len = 0;
        // まず文字数を受け取る
        int result = recv(g_Socket, (char*)&len, sizeof(int), 0);

        if (result <= 0 || len <= 0) {
            // 相手が切断したか、エラー
            return std::vector<char>();
        }

        // 次に文字数分の本体を受け取る
        std::vector<char> buffer(len + 1, '\0');
        result = recv(g_Socket, buffer.data(), len, 0);

        if (result <= 0) {
            return std::vector<char>();
        }

        return buffer;
    }

    // ---------------------------------------------------------
    // 終了処理
    // ---------------------------------------------------------
    static void Cleanup() {
        if (g_Socket != INVALID_SOCKET) {
            closesocket(g_Socket);
            g_Socket = INVALID_SOCKET;
        }
        WSACleanup();
    }
} // namespace WinsockWrapper

// =========================================================================
// 学生が使うためのグローバル関数エイリアス
// =========================================================================
inline static bool Connect() { return WinsockWrapper::Connect(); }
inline static void Send(std::vector<char> msg) { WinsockWrapper::Send(msg); }
inline static std::vector<char> Receive() { return WinsockWrapper::Receive(); }
inline static void CleanupNetwork() { WinsockWrapper::Cleanup(); }

#endif // WINSOCK_WRAPPER_H