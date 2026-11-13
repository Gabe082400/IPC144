#include "lab6.h"

void makeChange(int cents, int* quarters, int* dimes, int* nickels)
{
    int lastDigit = cents % 10;
    int rounded;

    if (lastDigit == 1 || lastDigit == 2 || lastDigit == 6 || lastDigit == 7)
    {
        rounded = cents - (cents % 5);
    }
    else if (lastDigit == 3 || lastDigit == 4 || lastDigit == 8 || lastDigit == 9)
    {
        rounded = cents + (5 - (cents % 5));
    }
    else
    {
        rounded = cents;
    }

    *quarters = rounded / 25;
    rounded = rounded % 25;

    *dimes = rounded / 10;
    rounded = rounded % 10;

    *nickels = rounded / 5;
}

void getBills(int money, int* hundreds, int* fifties, int* twenties, int* tens,
              int* fives, int* toonies, int* loonies)
{
    *hundreds = money / 100;
    money = money % 100;

    *fifties = money / 50;
    money = money % 50;

    *twenties = money / 20;
    money = money % 20;

    *tens = money / 10;
    money = money % 10;

    *fives = money / 5;
    money = money % 5;

    *toonies = money / 2;
    money = money % 2;

    *loonies = money;
}

double fromCAD(const struct Currency* currency, double money)
{
    return money * currency->exchangeRate;
}

double toCAD(const struct Currency* currency, double money)
{
    return money / currency->exchangeRate;
}

void getDollarsAndCents(double money, int* dollarPart, int* centPart)
{
    int totalCents = (int)(money * 100 + 0.5);
    *dollarPart = totalCents / 100;
    *centPart = totalCents % 100;
}
