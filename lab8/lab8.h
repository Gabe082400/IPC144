#ifndef LAB8_H
#define LAB8_H

#include <stdio.h>

#define MAX_KIOSKS 10
#define MAX_CURRENCY 10
#define ISO_LEN 10
#define FULLNAME_LEN 50

struct Currency
{
    char iso[ISO_LEN];
    char fullName[FULLNAME_LEN];
    double rate;
};

struct ExchangeKiosk
{
    int storeID;
    double commission;
    double profit;
    int numCurrency;
    struct Currency currencies[MAX_CURRENCY];
};

void displayKiosk(struct ExchangeKiosk* k);
int loadKiosks(const char* filename, struct ExchangeKiosk kiosks[], int maxKiosks);
void loadCurrencies(const char* filename, struct ExchangeKiosk kiosks[], int numKiosks);
int loadTransactions(const char* filename, struct ExchangeKiosk kiosks[], int maxKiosks);

#endif
