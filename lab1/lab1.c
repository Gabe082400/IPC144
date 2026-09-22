/***************************************************************** 

    File: lab1.c

    Author:       [Your Name]
    Seneca email: [Your Seneca email address]

    To compile program on matrix type:
        gcc -Wall lab1.c -o lab1
    To run program on matrix type:
        ./lab1
        
***************************************************************/

// Uncomment the line below IF you are using Visual Studio (MSVC compiler)
// #define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

#define PI 3.14159

int main(void)
{
    double radius = 0.0;
    double diameter = 0.0;
    double circumference = 0.0;
    double area = 0.0;

    printf("Please enter a radius of a circle: ");
    scanf("%lf", &radius);

    diameter = 2.0 * radius;
    circumference = PI * diameter;
    area = PI * radius * radius;

    printf("The diameter of the circle with radius of %.2f is %.2f\n", radius, diameter);
    printf("The circumference of the circle with radius of %.2f is %.2f\n", radius, circumference);
    printf("The area of the circle with radius of %.2f is %.2f\n", radius, area);

    return 0;
}
