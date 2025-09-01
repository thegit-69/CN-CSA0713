#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

#define DNS_PORT 53
#define BUF_SIZE 512

// DNS header structure
struct DNS_HEADER {
    unsigned short id;       // identification number
    unsigned char rd :1;     // recursion desired
    unsigned char tc :1;     // truncated message
    unsigned char aa :1;     // authoritive answer
    unsigned char opcode :4; // purpose of message
    unsigned char qr :1;     // query/response flag

    unsigned char rcode :4;  // response code
    unsigned char cd :1;     // checking disabled
    unsigned char ad :1;     // authenticated data
    unsigned char z :1;      // its z! reserved
    unsigned char ra :1;     // recursion available

    unsigned short q_count;  // number of question entries
    unsigned short ans_count;// number of answer entries
    unsigned short auth_count;
    unsigned short add_count;
};

// Constant sized fields of query structure
struct QUESTION {
    unsigned short qtype;
    unsigned short qclass;
};

// Resource record answer
#pragma pack(push, 1)
struct R_DATA {
    unsigned short type;
    unsigned short _class;
    unsigned int ttl;
    unsigned short data_len;
};
#pragma pack(pop)

// Converts hostname (e.g. "www.google.com") to DNS query format
void ChangetoDnsNameFormat(unsigned char* dns, unsigned char* host) {
    int lock = 0 , i;
    strcat((char*)host,".");
    for(i = 0 ; i < strlen((char*)host) ; i++) {
        if(host[i]=='.') {
            *dns++ = i-lock;
            for(;lock<i;lock++) {
                *dns++=host[lock];
            }
            lock++;
        }
    }
    *dns++='\0';
}

int main() {
    WSADATA wsa;
    SOCKET sock;
    struct sockaddr_in dest;
    unsigned char buf[BUF_SIZE], *qname;
    struct DNS_HEADER *dns = NULL;
    struct QUESTION *qinfo = NULL;
    int i;

    char hostname[100];
    printf("Enter hostname to resolve: ");
    scanf("%s", hostname);

    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if(sock == INVALID_SOCKET) {
        printf("Socket creation failed\n");
        WSACleanup();
        return 1;
    }

    dest.sin_family = AF_INET;
    dest.sin_port = htons(DNS_PORT);
    dest.sin_addr.s_addr = inet_addr("8.8.8.8"); // Google Public DNS

    dns = (struct DNS_HEADER *)&buf;
    dns->id = (unsigned short) htons(GetCurrentProcessId());
    dns->qr = 0;     // query
    dns->opcode = 0; // standard query
    dns->aa = 0;
    dns->tc = 0;
    dns->rd = 1;     // recursion desired
    dns->ra = 0;
    dns->z = 0;
    dns->ad = 0;
    dns->cd = 0;
    dns->rcode = 0;
    dns->q_count = htons(1); // one question
    dns->ans_count = 0;
    dns->auth_count = 0;
    dns->add_count = 0;

    // point to the query portion
    qname =(unsigned char*)&buf[sizeof(struct DNS_HEADER)];
    ChangetoDnsNameFormat(qname , (unsigned char*)hostname);
    qinfo =(struct QUESTION*)&buf[sizeof(struct DNS_HEADER) + (strlen((const char*)qname) + 1)];

    qinfo->qtype = htons(1);   // type A
    qinfo->qclass = htons(1);  // class IN

    int query_size = sizeof(struct DNS_HEADER) + (strlen((const char*)qname)+1) + sizeof(struct QUESTION);

    // send DNS query
    if(sendto(sock,(char*)buf,query_size,0,(struct sockaddr*)&dest,sizeof(dest)) < 0) {
        printf("Send failed\n");
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    // receive response
    int len = sizeof(dest);
    int resp_size = recvfrom(sock,(char*)buf,BUF_SIZE,0,(struct sockaddr*)&dest,&len);
    if(resp_size < 0) {
        printf("Receive failed\n");
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    // skip header and question
    unsigned char *reader = &buf[query_size];
    // read answer
    reader += 2; // pointer
    struct R_DATA *rdata = (struct R_DATA*)reader;
    reader += sizeof(struct R_DATA);

    if(ntohs(rdata->type) == 1) { // A record
        long *p;
        p = (long*)reader;
        struct in_addr addr;
        addr.s_addr = *p;
        printf("Resolved IP: %s\n", inet_ntoa(addr));
    } else {
        printf("No A record found.\n");
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
