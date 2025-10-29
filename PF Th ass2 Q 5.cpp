#include <stdio.h>
#include <string.h>

// Reverse a string
void reverseString(char str[]) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Toggle 2nd and 5th bits safely using unsigned char
void toggleBits(unsigned char *c) {
    *c = *c ^ (1 << 1);  // Toggle 2nd bit
    *c = *c ^ (1 << 4);  // Toggle 5th bit
}

// Encode function
void encodeMessage(char message[]) {
    reverseString(message);
    for (int i = 0; i < strlen(message); i++) {
    unsigned char temp = (unsigned char)message[i];
    toggleBits(&temp);
    message[i] = (char)temp;
}

    printf("\nEncoded Message: %s\n", message);
}

// Decode function
void decodeMessage(char message[]) {
    for (int i = 0; i < strlen(message); i++) {
        unsigned char temp = (unsigned char)message[i];
        toggleBits(&temp);   // Untoggle bits
        message[i] = (char)temp;
    }
    reverseString(message);
    printf("\nDecoded Message: %s\n", message);
}

// Main menu
int main() {
    char message[256];
    int choice;

    printf("===== TCS Secure Message Encoder/Decoder =====\n");

    do {
        printf("\n1. Encode Message\n2. Decode Message\n3. Exit\nEnter choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline

        switch (choice) {
            case 1:
                printf("Enter message to encode: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0';
                encodeMessage(message);
                break;

            case 2:
                printf("Enter message to decode: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0';
                decodeMessage(message);
                break;

            case 3:
                printf("Exiting program. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 3);
    printf("Original: %c (%d)\n", message[i], message[i]);

    return 0;
}
