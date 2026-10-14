#include "lab4.h"
#include <stdio.h>

int main(void)
{
    int choice;
    int n;
    int result;

    while(1)
    {
        // 
        choice = getMenuChoice();

        if(choice == 0)
        {
            break;
        }
        else if(choice == 1)
        {
            // 2^n ：0 ~ 30
            n = readIntInRange(0, 30);
            result = twoToPowerOfN(n);
            printf("2^%d = %d\n", n, result);
        }
        else if(choice == 2)
        {
            // n! ：0 ~ 12
            n = readIntInRange(0, 12);
            result = factorial(n);
            printf("%d! = %d\n", n, result);
        }
        else if(choice == 3)
        {
            // fibonacci ：0 ~ 45
            n = readIntInRange(0, 45);
            result = fibonacci(n);
            printf("fibonacci(%d) = %d\n", n, result);
        }
    }
    return 0;
}
