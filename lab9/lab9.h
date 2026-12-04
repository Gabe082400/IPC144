#ifndef LAB9_H
#define LAB9_H

#include <stdio.h>

#define MAX_KIOSKS 10
#define MAX_CURRENCY 20

typedef struct
{
    char iso[4];
    char fullName[50];
    double rate;
} Currency;

typedef struct
{
    int id;
    double commissionRate;
    Currency currencies[MAX_CURRENCY];
    int currencyCount;
    double totalIn;
    double totalOut;
} Kiosk;

extern FILE* transFile;

int loadKiosks(Kiosk kiosks[], int* count);
int loadCurrencies(Kiosk kiosks[], int kioskCount);
int createTransFile();
void printTitle();
void showMenu();
void displayKioskInfo(Kiosk kiosks[], int count);
int selectKiosk(Kiosk kiosks[], int count);
void useKiosk(Kiosk kiosks[], int count);
void addCurrency(Kiosk kiosks[], int count);
void endOfDayReport(Kiosk kiosks[], int count);

#endif
