#ifndef LAB9_H
#define LAB9_H

#include <stdio.h>

#define MAX_KIOSKS 10
#define MAX_CURRENCY 20
#define ISO_LEN 3

// 
typedef struct
{
    char iso[ISO_LEN + 1];
    char name[50];
    double rate;
} Currency;

// 
typedef struct
{
    int id;
    Currency currencies[MAX_CURRENCY];
    int currencyCount;
    double totalIn;
    double totalOut;
} Kiosk;

// 
extern FILE* transFile;

// 
int loadKiosks(const char* filename, Kiosk kiosks[]);
int loadCurrencies(const char* filename, Kiosk kiosks[]);
int createTransFile();
void printTitle();
void showMainMenu();
void displayKioskInfo(Kiosk kiosks[], int kioskCount);
int selectKiosk(Kiosk kiosks[], int kioskCount);
int useKiosk(Kiosk kiosks[], int kioskCount);
int addCurrency(Kiosk kiosks[], int kioskCount);
void endOfDayReport(Kiosk kiosks[], int kioskCount);

#endif
