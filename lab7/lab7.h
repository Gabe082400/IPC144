#ifndef LAB7_H
#define LAB7_H

// currency info
struct Currency
{
    char iso[4];
    double rate;
    char fullName[101];
};

// track trades for one currency
struct Statistics
{
    int numTransactions;
    double toCAD;
    double fromCAD;
};

// exchange kiosk
struct ExchangeKiosk
{
    int storeID;
    struct Currency currencies[20];
    struct Statistics stats[20];
    int numCurrency;
    double commission;
    double profit;
};

double fromCAD(const struct Currency* currency, double money);
double toCAD(const struct Currency* currency, double money);
void displayKioskInfo(const struct ExchangeKiosk* kiosk);
int addCurrency(struct ExchangeKiosk* kiosk, const struct Currency* newCurrency);
int handleTransaction(struct ExchangeKiosk* kiosk, int currencyIdx, int isToCAD, double amount);
void printStats(const struct ExchangeKiosk* kiosk);

#endif
