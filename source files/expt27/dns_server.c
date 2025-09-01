#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

#pragma comment(lib,"ws2_32.lib")

#define PORT 8053
#define BUF_SIZE 1024

// DNS Table (static)
struct dns_entry {
    char hostname[50];
    char ip[16];
} table[] = {
    {"example.com", "93.184.216.34"},
    {"google.com", "142.250.182.206"},
    {"yahoo.com", "98.137.11.163"},
    {"localhost", "127.0.0.1"}
};

int main() {
    WSADATA wsa;
    SOCKET sockfd;
    struct sockaddr_in serverAddr, clientAddr;
    char buffer[BUF_SIZE];
    int len, recv_len, i, found;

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
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        printf("Bind failed\n");
        closesocket(sockfd);
        WSACleanup();
        return 1;
    }

    printf("DNS Server listening on port %d...\n", PORT);

    len = sizeof(clientAddr);

    while (1) {
        memset(buffer, 0, BUF_SIZE);
        recv_len = recvfrom(sockfd, buffer, BUF_SIZE, 0,
                            (struct sockaddr*)&clientAddr, &len);

        if (recv_len == SOCKET_ERROR) {
            printf("recvfrom() failed\n");
            break;
        }

        buffer[recv_len] = '\0';
        printf("Query received: %s\n", buffer);

        found = 0;
        for (i = 0; i < sizeof(table)/sizeof(table[0]); i++) {
            if (strcmp(buffer, table[i].hostname) == 0) {
                sendto(sockfd, table[i].ip, strlen(table[i].ip), 0,
                       (struct sockaddr*)&clientAddr, len);
                printf("Replied with IP: %s\n", table[i].ip);
                found = 1;
                break;
            }
        }

        if (!found) {
            char *msg = "Not found";
            sendto(sockfd, msg, strlen(msg), 0,
                   (struct sockaddr*)&clientAddr, len);
            printf("Hostname not found\n");
        }
    }

    closesocket(sockfd);
    WSACleanup();
    return 0;
}
