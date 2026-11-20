#include "lab7.h"
#include <stdio.h>

double fromCAD(const struct Currency* currency, double money)
{
    return money * currency->rate;
}

double toCAD(const struct Currency* currency, double money)
{
    return money / currency->rate;
}

void displayKioskInfo(const struct ExchangeKiosk* kiosk)
{
    int i;
    printf("Kiosk #%d - %.2f%% commission\n", kiosk->storeID, kiosk->commission * 100);
    printf("Available Currencies:\n");
    for(i=0;i<kiosk->numCurrency;i++)
    {
        printf("%d. %s (%s)\n", i+1, kiosk->currencies[i].iso, kiosk->currencies[i].fullName);
    }
}

int addCurrency(struct ExchangeKiosk* kiosk, const struct Currency* newCurrency)
{
    if(kiosk->numCurrency >=20)
    {
        return kiosk->numCurrency;
    }
    kiosk->currencies[kiosk->numCurrency] = *newCurrency;
    kiosk->stats[kiosk->numCurrency].numTransactions = 0;
    kiosk->stats[kiosk->numCurrency].toCAD = 0.0;
    kiosk->stats[kiosk->numCurrency].fromCAD = 0.0;

    kiosk->numCurrency++;
    return kiosk->numCurrency;
}

int handleTransaction(struct ExchangeKiosk* kiosk, int currencyIdx, int isToCAD, double amount)
{
    if(currencyIdx < 0 || currencyIdx >= kiosk->numCurrency)
    {
        return 0;
    }
    struct Currency cur = kiosk->currencies[currencyIdx];
    double cadAmount;
    double converted;
    double commissionAmt;

    if(isToCAD == 1)
    {
        cadAmount = toCAD(&cur, amount);
        converted = cadAmount;
        commissionAmt = cadAmount * kiosk->commission;

        kiosk->stats[currencyIdx].numTransactions++;
        kiosk->stats[currencyIdx].toCAD += cadAmount;

        printf("Converting %s to Canadian Dollars\n", cur.fullName);
        printf("$%.2lf %s is $%.2lf CAD\n", amount, cur.iso, converted);
        printf("Commission: $%.2lf CAD\n", commissionAmt);
    }
    else
    {
        cadAmount = amount;
        converted = fromCAD(&cur, amount);
        commissionAmt = cadAmount * kiosk->commission;

        kiosk->stats[currencyIdx].numTransactions++;
        kiosk->stats[currencyIdx].fromCAD += cadAmount;

        printf("Converting Canadian Dollars to %s\n", cur.fullName);
        printf("$%.2lf CAD is $%.2lf %s\n", amount, converted, cur.iso);
        printf("Commission: $%.2lf CAD\n", commissionAmt);
    }
    kiosk->profit += commissionAmt;
    return 1;
}

void printStats(const struct ExchangeKiosk* kiosk)
{
    int i;
    for(i=0;i<kiosk->numCurrency;i++)
    {
        printf("%s - %d: $%.2lf; $%.2lf\n",
        kiosk->currencies[i].iso,
        kiosk->stats[i].numTransactions,
        kiosk->stats[i].fromCAD,
        kiosk->stats[i].toCAD);
    }
}
