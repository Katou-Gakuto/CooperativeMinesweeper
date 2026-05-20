// 警告回避のおまじない
#define _WINSOCK_DEPRECATED_NO_WARNINGS

#include <iostream>
#include <string>
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")

int main() {
    // ==========================================
    // 【おまじない】通信の準備 
    // ==========================================
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 0), &wsaData);
    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);

    // ==========================================
    // 1. 接続先とプロフィールの設定
    // ==========================================
    std::string ip, name, color;

    std::cout << "=== 送信プログラム ===" << std::endl;
    std::cout << "接続先のIPアドレスを入力してね (自分のPCなら 127.0.0.1): ";
    std::getline(std::cin, ip);

    std::cout << "あなたの名前を入力してね: ";
    std::getline(std::cin, name);

    std::cout << "文字色を選んでね (31:赤, 32:緑, 33:黄, 34:青, 36:水色): ";
    std::getline(std::cin, color);

    // 接続設定
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(50000); // ポート番号は50000番に固定
    server.sin_addr.s_addr = inet_addr(ip.c_str());

    std::cout << "接続中..." << std::endl;
    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) != 0) {
        std::cout << "接続失敗！受信側が起動しているか、IPが合っているか確認してね。" << std::endl;
        return 1;
    }
    std::cout << "接続成功！メッセージを送れるよ。" << std::endl;

    // ==========================================
    // 2. メッセージ送信ループ
    // ==========================================
    std::string message;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, message);

        // quitと入力されたらループを抜ける
        if (message == "quit") {
            break;
        }

        // 【プロトコルのエンコード】文字列を繋ぎ合わせて1つのパケットにする
        // ルール: 名前 | 色番号 | メッセージ | EOF
        std::string packet = name + "|" + color + "|" + message + "|EOF";

        // ネットワークへ送信！
        send(sock, packet.c_str(), packet.length(), 0);
    }

    // 後片付け
    closesocket(sock);
    WSACleanup();
    std::cout << "通信を終了しました。" << std::endl;

    return 0;
}