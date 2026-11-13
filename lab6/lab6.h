#ifndef LAB6_H
#define LAB6_H

struct Currency
{
    char name[50];
    char iso[4];
    double exchangeRate;
};

void makeChange(int cents, int* quarters, int* dimes, int* nickels);
void getBills(int money, int* hundreds, int* fifties, int* twenties, int* tens,
              int* fives, int* toonies, int* loonies);
double fromCAD(const struct Currency* currency, double money);
double toCAD(const struct Currency* currency, double money);
void getDollarsAndCents(double money, int* dollarPart, int* centPart);

#endif
