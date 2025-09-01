#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib,"ws2_32.lib")

#define PORT 9091
#define BUF_SIZE 1024

int main() {
    WSADATA wsa;
    SOCKET server_fd, client_fd;
    struct sockaddr_in serverAddr, clientAddr;
    char buffer[BUF_SIZE], msg[BUF_SIZE];
    int clientLen;

    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        printf("Socket creation failed\n");
        WSACleanup();
        return 1;
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    // Bind
    if (bind(server_fd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        printf("Bind failed\n");
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    // Listen
    if (listen(server_fd, 3) == SOCKET_ERROR) {
        printf("Listen failed\n");
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    printf("Chat server listening on port %d...\n", PORT);

    clientLen = sizeof(clientAddr);
    client_fd = accept(server_fd, (struct sockaddr*)&clientAddr, &clientLen);
    if (client_fd == INVALID_SOCKET) {
        printf("Accept failed\n");
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    printf("Client connected! Start chatting...\n");

    while (1) {
        memset(buffer, 0, BUF_SIZE);
        int bytes = recv(client_fd, buffer, BUF_SIZE, 0);
        if (bytes <= 0) break;

        printf("Client: %s\n", buffer);

        if (strcmp(buffer, "exit") == 0) break;

        printf("You: ");
        fgets(msg, BUF_SIZE, stdin);
        msg[strcspn(msg, "\n")] = 0; // remove newline

        send(client_fd, msg, strlen(msg), 0);

        if (strcmp(msg, "exit") == 0) break;
    }

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}
