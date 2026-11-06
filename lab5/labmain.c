/*
  IPC144 Lab5
  Secret Message Machine Main Program
  File: lab5main.c
*/
#include "lab5.h"
#include <stdio.h>
#include <string.h>

#define MSG_LEN 256

int main(void)
{
    int choice;
    char message[MSG_LEN] = {0};

    while (1)
    {
        printMenu();

        // Read and validate menu selection
        if (scanf("%d", &choice) != 1)
        {
            // Clear leftover bad input from buffer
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

        // Consume newline left by scanf to avoid empty fgets read
        getchar();

        printf("Enter message: ");
        fgets(message, MSG_LEN, stdin);
        // Remove the newline character captured by fgets
        message[strcspn(message, "\n")] = '\0';

        scramble(message);

        if (choice == 1)
        {
            printf("Encoded message: %s\n\n", message);
        }
        else if (choice == 2)
        {
            printf("Decoded message: %s\n\n", message);
        }
    }

    return 0;
}
