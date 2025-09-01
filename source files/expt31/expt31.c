#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

struct ARPTable {
    char ip[16];
    char mac[18];
};

int main() {
    struct ARPTable table[MAX] = {
        {"192.168.1.1", "00:0a:95:9d:68:16"},
        {"192.168.1.2", "00:0a:95:9d:68:17"},
        {"192.168.1.3", "00:0a:95:9d:68:18"},
    };

    int n = 3; // initial entries
    char queryIP[16];
    int found = 0;

    printf("ARP Table Simulation\n");
    printf("---------------------\n");
    printf("Enter IP Address to resolve: ");
    scanf("%s", queryIP);

    // Search in ARP table
    for (int i = 0; i < n; i++) {
        if (strcmp(queryIP, table[i].ip) == 0) {
            printf("ARP Reply: MAC Address of %s is %s\n", queryIP, table[i].mac);
            found = 1;
            break;
        }
    }

    // If not found → simulate ARP request
    if (!found) {
        printf("IP %s not found in ARP Table\n", queryIP);
        printf("Sending ARP Request...\n");

        // Fake response
        strcpy(table[n].ip, queryIP);
        strcpy(table[n].mac, "00:0a:95:9d:68:XX"); // simulate new MAC
        printf("Received ARP Reply. MAC = %s\n", table[n].mac);

        n++;
    }

    // Print ARP Table
    printf("\nUpdated ARP Table:\n");
    for (int i = 0; i < n; i++) {
        printf("%s --> %s\n", table[i].ip, table[i].mac);
    }

    return 0;
}
