#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int i, ch, lp;
    char cipher[50], plain[50];
    char key[50];
    
    while (1) {
        printf("\n----- MENU -----\n");
        printf("1: Data Encryption\n");
        printf("2: Data Decryption\n");
        printf("3: Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);
        getchar();
        
        switch (ch) {
            case 1:
                printf("\nData Encryption\n");
                printf("Enter the plain text: ");
                fgets(plain, sizeof(plain), stdin);
                plain[strcspn(plain, "\n")] = '\0';
                
                printf("Enter the encryption key: ");
                fgets(key, sizeof(key), stdin);
                key[strcspn(key, "\n")] = '\0';
                
                lp = strlen(key);
                for (i = 0; plain[i] != '\0'; i++) {
                    cipher[i] = plain[i] ^ lp;
                }
                cipher[i] = '\0';
                
                printf("The encrypted text is: ");
                puts(cipher);
                break;
                
            case 2:
                printf("\nData Decryption\n");
                for (i = 0; cipher[i] != '\0'; i++) {
                    plain[i] = cipher[i] ^ lp;
                }
                plain[i] = '\0';
                
                printf("Decrypted text is: ");
                puts(plain);
                break;
                
            case 3:
                exit(0);
                break;
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
