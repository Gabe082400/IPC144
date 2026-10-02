#include <stdio.h>

// ========== Function Prototypes (at top of file, ends with ;) ==========
char toUpper(char letter);
int readAge(void);
int readDayOfWeek(void);
int readHasCoupon(void);
double ticketPrice(int age, int hasCoupon, int dayOfWeek);

// ========== Function Definitions: followed by {, NO semicolon at the end ==========
char toUpper(char letter)
{
    if (letter >= 'a' && letter <= 'z')
    {
        return letter - ('a' - 'A');
    }
    else
    {
        return letter;
    }
}

int readAge(void)
{
    int age;
    printf("Please enter the age of the customer: ");
    scanf("%d", &age);
    return age;
}

int readDayOfWeek(void)
{
    int day;
    printf("Days of the week\n");
    printf("1) Sunday\n");
    printf("2) Monday\n");
    printf("3) Tuesday\n");
    printf("4) Wednesday\n");
    printf("5) Thursday\n");
    printf("6) Friday\n");
    printf("7) Saturday\n");
    printf("Please enter the day of the week you wish to see the movie (1 to 7): ");
    scanf("%d", &day);
    return day;
}

int readHasCoupon(void)
{
    char input;
    printf("Do you have a coupon? (Y or N): ");
    scanf(" %c", &input);
    input = toUpper(input);
    if (input == 'Y')
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

double ticketPrice(int age, int hasCoupon, int dayOfWeek)
{
    double price;

    // Monday fixed price = 8.00
    if (dayOfWeek == 2)
    {
        price = 8.00;
    }
    else
    {
        // ===== Base price rules =====
        if (age < 13)
        {
            price = 9.00;   // child price
        }
        else
        {
            price = 15.00;   // adult price
        }

        // Coupon discount: subtract $4.00
        if (hasCoupon == 1)
        {
            price = price - 4.00;
        }
    }

    return price;
}


