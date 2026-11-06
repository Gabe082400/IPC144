/*
  IPC144 Lab5
  Secret Message Machine
  File: lab5.c
*/
#include "lab5.h"
#include <ctype.h>

int countAlpha(const char message[])
{
    int count = 0;
    int i = 0;
    while (message[i] != '\0')
    {
        if (isalpha((unsigned char)message[i]))
        {
            count++;
        }
        i++;
    }
    return count;
}

int numChars(const char message[])
{
    int len = 0;
    while (message[len] != '\0')
    {
        len++;
    }
    return len;
}

void reverse(char message[])
{
    int i, j;
    int length = numChars(message);
    char temp;
    for (i = 0, j = length - 1; i < j; i++, j--)
    {
        temp = message[i];
        message[i] = message[j];
        message[j] = temp;
    }
}

char encode(char ch, int key)
{
    if (islower((unsigned char)ch))
    {
        ch = ((ch - 'a') + key) % 26 + 'a';
    }
    else if (isupper((unsigned char)ch))
    {
        ch = ((ch - 'A') + key) % 26 + 'A';
    }
    else if (isdigit((unsigned char)ch))
    {
        ch = ((ch - '0') + key) % 10 + '0';
    }
    // non-alpha, non-digit: leave unchanged
    return ch;
}

char decode(char ch, int key)
{
    if (islower((unsigned char)ch))
    {
        ch = ((ch - 'a') - key + 26) % 26 + 'a';
    }
    else if (isupper((unsigned char)ch))
    {
        ch = ((ch - 'A') - key + 26) % 26 + 'A';
    }
    else if (isdigit((unsigned char)ch))
    {
        ch = ((ch - '0') - key + 10) % 10 + '0';
    }
    // non-alpha, non-digit: leave unchanged
    return ch;
}

void scramble(char message[], const int key[], int start)
{
    int i;
    int keyLen = 11;
    int msgLen = numChars(message);
    int keyPos = start;

    for (i = 0; i < msgLen; i++)
    {
        char ch = message[i];
        if (isalpha((unsigned char)ch) || isdigit((unsigned char)ch))
        {
            message[i] = encode(ch, key[keyPos]);
            keyPos = (keyPos + 1) % keyLen;
        }
    }
    reverse(message);
}

void unscramble(char message[], const int key[], int start)
{
    int i;
    int keyLen = 11;
    int msgLen = numChars(message);
    int keyPos = start;

    reverse(message);
    for (i = 0; i < msgLen; i++)
    {
        char ch = message[i];
        if (isalpha((unsigned char)ch) || isdigit((unsigned char)ch))
        {
            message[i] = decode(ch, key[keyPos]);
            keyPos = (keyPos + 1) % keyLen;
        }
    }
}

void readMessage(char message[], int max)
{
    int i = 0;
    char c;
    while (i < max - 1 && (c = getchar()) != '\n')
    {
        message[i++] = c;
    }
    message[i] = '\0';
    if (c != '\n')
    {
        while (getchar() != '\n');
    }
}

void printMenu(void)
{
    printf("IPC Secret Message Machine ==========================\n");
    printf("1. Encode a message\n");
    printf("2. Decode a message\n");
    printf("0. QUIT\n");
    printf("Choice: ");
}
