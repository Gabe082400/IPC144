#include "lab4.h"
#include <stdio.h>

int readIntInRange(int min, int max)
{
    int value;
    int scanResult;

    do
    {
        scanResult = scanf("%d", &value);

        if (scanResult != 1 || value < min || value > max)
        {
            printf("Value out of range - must be between %d and %d inclusive: ", min, max);
            while(getchar() != '\n'){}
        }

    } while (scanResult != 1 || value < min || value > max);

    return value;
}
int getMenuChoice(void)
{
    int choice;
    int scanResult;

    printf("IPC Calculator\n");
    printf("1) Calculate 2^n\n");
    printf("2) Calculate n!\n");
    printf("3) Calculate the nth Fibonacci number\n");
    printf("0) Exit\n\n");
    printf("Please enter your choice: ");

    scanResult = scanf("%d", &choice);

    while (scanResult != 1 || choice < 0 || choice > 3)
    {
        while(getchar() != '\n'){}
        printf("Value out of range - must be between 0 and 3 inclusive: ");
        scanResult = scanf("%d", &choice);
    }

    return choice;
}
int twoToPowerOfN(int n)
{
    int result = 1;
    int i;
    // iterative 
    for(i = 0; i < n; i++)
    {
        result = result * 2;
    }
    return result;
}
int factorial(int n)
{
    int result = 1;
    int i;
    // 
    for(i = 2; i <= n; i++)
    {
        result = result * i;
    }
    return result;
}
int fibonacci(int n)
{
    int prev = 0;
    int curr = 1;
    int next;
    int i;

    if (n == 0)
    {
        return 0;
    }
    if (n == 1)
    {
        return 1;
    }

    // n>1  "must apply at least one loop"
    for(i = 2; i <= n; i++)
    {
        next = prev + curr;
        prev = curr;
        curr = next;
    }
    return curr;
}

