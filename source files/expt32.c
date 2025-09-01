#include <stdio.h>
#include <string.h>

#define MAX 100

// Function to perform bit stuffing
void bitStuffing(char data[], char stuffed[]) {
    int i, j = 0, count = 0;
    int n = strlen(data);

    // Add flag at the beginning
    strcpy(stuffed, "01111110");
    j = 8; // position after flag

    for (i = 0; i < n; i++) {
        stuffed[j++] = data[i];

        if (data[i] == '1') {
            count++;
            if (count == 5) {
                stuffed[j++] = '0'; // Stuff a 0
                count = 0;
            }
        } else {
            count = 0;
        }
    }

    // Add flag at the end
    strcpy(&stuffed[j], "01111110");
}

// Function to perform bit de-stuffing
void bitDeStuffing(char stuffed[], char destuffed[]) {
    int i, j = 0, count = 0;
    int n = strlen(stuffed);

    // Skip starting flag (8 bits) and ending flag
    for (i = 8; i < n - 8; i++) {
        destuffed[j++] = stuffed[i];

        if (stuffed[i] == '1') {
            count++;
            if (count == 5 && stuffed[i+1] == '0') {
                i++;     // skip stuffed 0
                count = 0;
            }
        } else {
            count = 0;
        }
    }
    destuffed[j] = '\0';
}

int main() {
    char data[MAX], stuffed[2*MAX], destuffed[MAX];

    printf("Enter binary data: ");
    scanf("%s", data);

    bitStuffing(data, stuffed);
    printf("\nAfter Bit Stuffing : %s\n", stuffed);

    bitDeStuffing(stuffed, destuffed);
    printf("After Bit De-stuffing : %s\n", destuffed);

    return 0;
}
