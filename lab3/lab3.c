#include <stdio.h>

char toUpper(char letter);
int isLower(char letter);
int readAge(void);
int readDayOfWeek(void);
int readHasCoupon(void);
double ticketPrice(int age, int hasCoupon, int dayOfWeek);


int isLower(char letter)
{
    if (letter >= 'a' && letter <= 'z')
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

char toUpper(char letter)
{
    if (isLower(letter))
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
    double base;

    // Monday fixed price = $5
    if (dayOfWeek == 2)
    {
        price = 5.00;
    }
    else
    {
        // Assign base price for each day
        if (dayOfWeek == 1)
        {
            base = 10.00;
        }
        else if (dayOfWeek == 3 || dayOfWeek == 5)
        {
            base = 12.00;
        }
        else
        {
            // day 4, 6, 7: Wed, Fri, Sat
            base = 15.00;
        }

        // Apply child discount (age <= 12 multiply by 0.8)
        if (age <= 12)
        {
            price = base * 0.80;
        }
        else
        {
            price = base;
        }

        // Apply coupon discount
        if (hasCoupon == 1)
        {
            price = price * 0.80;
        }
    }
    return price;
}

// ========= main  =========
int main(void)
{
    int day, age, coupon;
    double result;

    day = readDayOfWeek();

    if (day == 2)
    {
        // monday no name and coupon
        result = ticketPrice(0,0,day);
    }
    else
    {
        age = readAge();
        coupon = readHasCoupon();
        result = ticketPrice(age, coupon, day);
    }

    printf("Your ticket will cost: $%.2f\n", result);
    return 0;
}
