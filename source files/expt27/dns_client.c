#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

#pragma comment(lib,"ws2_32.lib")

#define SERVER_IP "127.0.0.1"
#define PORT 8053
#define BUF_SIZE 1024

int main() {
    WSADATA wsa;
    SOCKET sockfd;
    struct sockaddr_in serverAddr;
    char buffer[BUF_SIZE];
    char query[50];
    int serverLen = sizeof(serverAddr);

    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    // Create UDP socket
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) == INVALID_SOCKET) {
        printf("Socket creation failed\n");
        WSACleanup();
        return 1;
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr(SERVER_IP);

    printf("Enter hostname to resolve: ");
    scanf("%s", query);

    sendto(sockfd, query, strlen(query), 0,
           (struct sockaddr*)&serverAddr, serverLen);

    memset(buffer, 0, BUF_SIZE);
    recvfrom(sockfd, buffer, BUF_SIZE, 0,
             (struct sockaddr*)&serverAddr, &serverLen);

    printf("Response from server: %s\n", buffer);

    closesocket(sockfd);
    WSACleanup();
    return 0;
}
