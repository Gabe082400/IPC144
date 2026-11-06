/*
  IPC144 Lab5
  Secret Message Machine Main Program
  File: lab5main.c
*/
#include "lab5.h"

#define MSG_MAX 256
const int secretKey[] = { 3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5 };

int main(void)
{
    int choice;
    char message[MSG_MAX] = {0};
    int savedStart = 0;

    while (1)
    {
        printMenu();
        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            printf("Invalid choice: Enter 0, 1, or 2.\n\n");
            continue;
        }

        if (choice < 0 || choice > 2)
        {
            printf("Invalid choice: Enter 0, 1, or 2.\n\n");
            continue;
        }

        if (choice == 0)
        {
            break;
        }

        getchar();
        printf("Enter message: ");
        readMessage(message, MSG_MAX);

        if (choice == 1)
        {
            savedStart = countAlpha(message) % 11;
            scramble(message, secretKey, savedStart);
            printf("Encoded message: %s\n\n", message);
            printf("(start used for this encode: %d)\n\n", savedStart);
        }
        else if (choice == 2)
        {
            unscramble(message, secretKey, savedStart);
            printf("Decoded message: %s\n\n", message);
        }
    }

    return 0;
}
