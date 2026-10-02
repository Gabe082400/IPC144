#include <stdio.h>

// Check if a character is a lowercase letter
int isLower(char letter);

// Convert lowercase character to uppercase
char toUpper(char letter);

// Get customer age input
int readAge(void);

// Read day selection (1 to 7)
int readDayOfWeek(void);

// Check whether user has coupon
int readHasCoupon(void);

// Calculate final ticket cost
double ticketPrice(int age, int hasCoupon, int dayOfWeek);


int main(void)
{
    int dayOfWeek;
    int age = 0;
    int hasCoupon = 0;
    double ticketCost;

    // first get the day of week
    dayOfWeek = readDayOfWeek();

    // Monday does not require age or coupon input
    if (dayOfWeek != 2)
    {
        age = readAge();
        hasCoupon = readHasCoupon();
    }

    ticketCost = ticketPrice(age, hasCoupon, dayOfWeek);
    printf("Your ticket will cost: $%.2f\n", ticketCost);

    return 0;
}


int isLower(char letter)
{
    // check if char falls between a ~ z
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
    // convert lowercase by subtracting ascii difference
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
    char inputChar;
    printf("Do you have a coupon? (Y or N): ");
    scanf(" %c", &inputChar);

    // convert input to uppercase so y and Y both work
    inputChar = toUpper(inputChar);

    if (inputChar == 'Y')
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
    double basePrice;

    // Monday special flat price
    if (dayOfWeek == 2)
    {
        basePrice = 5.00;
    }
    else if (age <= 12)
    {
        // child price: cheaper for Tue/Wed/Thu
        if (dayOfWeek >=3 && dayOfWeek <=5)
        {
            basePrice = 7.00;
        }
        else
        {
            basePrice = 8.00;
        }
    }
    else if (age >= 65)
    {
        // senior price
        if (dayOfWeek >=3 && dayOfWeek <=5)
        {
            basePrice = 9.00;
        }
        else
        {
            basePrice = 10.00;
        }
    }
    else
    {
        // regular adult price
        if (dayOfWeek >=3 && dayOfWeek <=5)
        {
            basePrice = 12.00;
        }
        else
        {
            basePrice = 15.00;
        }
    }

    // Monday price has NO discount
    if (dayOfWeek == 2)
    {
        return basePrice;
    }
    else
    {
        // apply 20% discount if coupon exists
        if (hasCoupon == 1)
        {
            return basePrice * 0.80;
        }
        else
        {
            return basePrice;
        }
    }
}
