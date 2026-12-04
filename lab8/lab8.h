#ifndef LAB8_H
#define LAB8_H

// 
#define MAX_CURRENCY 20
#define MAX_KIOSKS   10
#define ISO_LEN      4
#define NAME_LEN     100

// 
struct Currency {
    char iso[ISO_LEN];
    double rate;
    char fullName[NAME_LEN];
};

struct Statistics {
    int numTransactions;
    double toCAD;
    double fromCAD;
};

struct ExchangeKiosk {
    int storeID;
    struct Currency currencies[MAX_CURRENCY];
    struct Statistics stats[MAX_CURRENCY];
    int numCurrency;
    double commission;
    double profit;
};

// 
double fromCAD(const struct Currency* currency, double money);
double toCAD(const struct Currency* currency, double money);
void displayKioskInfo(const struct ExchangeKiosk* kiosk);
int addCurrency(struct ExchangeKiosk* kiosk, const struct Currency* newCurrency);
int handleTransaction(struct ExchangeKiosk* kiosk, int currencyIdx, int isToCAD, double amount);
void printStats(const struct ExchangeKiosk* kiosk, FILE* out);


int isSameString(const char s1[], const char s2[]);
int findKioskIndex(int keyID, const struct ExchangeKiosk kiosks[], int numKiosks);
int findCurrencyIndex(const char keyIso[], const struct Currency currencies[], int numCurrency);
int loadKiosks(const char filename[], struct ExchangeKiosk kiosks[], int capacity);
int loadCurrencies(const char* filename, struct ExchangeKiosk kiosks[], int numKiosks);
int loadTransactions(const char* filename, struct ExchangeKiosk kiosks[], int numKiosks);
void printReport(const char* filename, const struct ExchangeKiosk kiosks[], int numKiosks);

#endif
