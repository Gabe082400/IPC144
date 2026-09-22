/***************************************************************** 

    File: lab1demo.c
    (Professor Demonstrated Solution)
	
    Author: [Your Name]
    Seneca email: [Your Seneca email address]

    To compile program on matrix type:
        gcc -Wall lab1demo.c -o demo
    To run program on matrix type:
        ./demo
        
***************************************************************/

// Uncomment the line below IF you are using Visual Studio (MSVC compiler)
// #define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

int main(void)
{
    int celsius = 0;
    double fahrenheit = 0.0;

    printf("Please enter the temperature in Celsius: ");
    scanf("%d", &celsius);

    fahrenheit = (9.0 / 5.0) * celsius + 32;

    printf("%d degrees Celsius is %.2f degrees Fahrenheit\n", celsius, fahrenheit);

    return 0;
}

