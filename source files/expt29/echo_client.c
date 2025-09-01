#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib,"ws2_32.lib")

#define PORT 9090
#define BUF_SIZE 1024

int main() {
    WSADATA wsa;
    SOCKET sock;
    struct sockaddr_in servAddr;
    char buffer[BUF_SIZE];
    char msg[BUF_SIZE];

    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        printf("Socket creation failed\n");
        WSACleanup();
        return 1;
    }

    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(PORT);
    servAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect
    if (connect(sock, (struct sockaddr*)&servAddr, sizeof(servAddr)) < 0) {
        printf("Connection failed\n");
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    while (1) {
        printf("Enter message (type 'exit' to quit): ");
        fgets(msg, BUF_SIZE, stdin);

        // Remove newline
        msg[strcspn(msg, "\n")] = 0;

        if (strcmp(msg, "exit") == 0) break;

        send(sock, msg, strlen(msg), 0);

        memset(buffer, 0, BUF_SIZE);
        int bytes = recv(sock, buffer, BUF_SIZE, 0);
        if (bytes <= 0) break;

        printf("Echo from server: %s\n", buffer);
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
