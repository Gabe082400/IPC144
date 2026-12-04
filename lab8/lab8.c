#include <stdio.h>
#include "lab8.h"

double toCAD(const struct Currency* currency, double money)
{
    return money / currency->rate;
}

double fromCAD(const struct Currency* currency, double money)
{
    return money * currency->rate;
}

void displayKioskInfo(const struct ExchangeKiosk* kiosk)
{
    printf("Kiosk #%d\n", kiosk->storeID);
    printf("Commission rate: %.2f%%\n", kiosk->commission * 100);
    printf("Profit: %.2f\n", kiosk->profit);
    printf("Supported currencies: ");
    for (int i = 0; i < kiosk->numCurrency; i++)
    {
        printf("%s ", kiosk->currencies[i].iso);
    }
    printf("\n");
}

int addCurrency(struct ExchangeKiosk* kiosk, const struct Currency* newCurrency)
{
    if (kiosk->numCurrency >= MAX_CURRENCY)
    {
        return 0;
    }
    kiosk->currencies[kiosk->numCurrency] = *newCurrency;
    kiosk->stats[kiosk->numCurrency].numTransactions = 0;
    kiosk->stats[kiosk->numCurrency].toCAD = 0.0;
    kiosk->stats[kiosk->numCurrency].fromCAD = 0.0;
    kiosk->numCurrency++;
    return 1;
}

int handleTransaction(struct ExchangeKiosk* kiosk, int currencyIdx, int isToCAD, double amount)
{
    if (currencyIdx < 0 || currencyIdx >= kiosk->numCurrency)
    {
        return 0;
    }
    struct Statistics* st = &kiosk->stats[currencyIdx];
    double commissionAmount = amount * kiosk->commission;
    st->numTransactions++;

    if (isToCAD)
    {
        st->toCAD += amount;
    }
    else
    {
        st->fromCAD += amount;
    }
    kiosk->profit += commissionAmount;
    return 1;
}

void printStats(const struct ExchangeKiosk* kiosk, FILE* out)
{
    for (int i = 0; i < kiosk->numCurrency; i++)
    {
        fprintf(out, "%s - %d: %.2f; %.2f\n",
                kiosk->currencies[i].iso,
                kiosk->stats[i].numTransactions,
                kiosk->stats[i].fromCAD,
                kiosk->stats[i].toCAD);
    }
}

int isSameString(const char s1[], const char s2[])
{
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0')
    {
        if (s1[i] != s2[i])
        {
            return 0;
        }
        i++;
    }
    if (s1[i] == '\0' && s2[i] == '\0')
    {
        return 1;
    }
    return 0;
}

int findKioskIndex(int keyID, const struct ExchangeKiosk kiosks[], int numKiosks)
{
    for (int i = 0; i < numKiosks; i++)
    {
        if (kiosks[i].storeID == keyID)
        {
            return i;
        }
    }
    return -1;
}

int findCurrencyIndex(const char keyIso[], const struct Currency currencies[], int numCurrency)
{
    for (int i = 0; i < numCurrency; i++)
    {
        if (isSameString(currencies[i].iso, keyIso))
        {
            return i;
        }
    }
    return -1;
}

int loadKiosks(const char filename[], struct ExchangeKiosk kiosks[], int capacity)
{
    FILE* fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return -1;
    }
    int count = 0;
    int id;
    double percentRate;
    // 读一行表头丢弃
    char line[256];
    fgets(line, sizeof(line), fp);

    while (fscanf(fp, "%d,%lf", &id, &percentRate) == 2 && count < capacity)
    {
        if (id > 0)
        {
            kiosks[count].storeID = id;
            kiosks[count].commission = percentRate / 100.0;
            kiosks[count].numCurrency = 0;
            kiosks[count].profit = 0.0;
            count++;
        }
    }
    fclose(fp);
    return count;
}

int loadCurrencies(const char* filename, struct ExchangeKiosk kiosks[], int numKiosks)
{
    FILE* fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return -1;
    }
    int added = 0;
    int kid;
    char iso[ISO_LEN];
    char fullName[NAME_LEN];
    double exchangeRate;
    char line[512];
    fgets(line, sizeof(line), fp);

    while (fscanf(fp, "%d|%3s|%[^|]|%lf", &kid, iso, fullName, &exchangeRate) == 4)
    {
        int kIdx = findKioskIndex(kid, kiosks, numKiosks);
        if (kIdx == -1)
            continue;

        int cIdx = findCurrencyIndex(iso, kiosks[kIdx].currencies, kiosks[kIdx].numCurrency);
        if (cIdx != -1)
            continue;

        struct Currency newCur;
        newCur.rate = exchangeRate;
        int i = 0;
        while (iso[i] != '\0')
        {
            newCur.iso[i] = iso[i];
            i++;
        }
        newCur.iso[i] = '\0';

        i = 0;
        while (fullName[i] != '\0')
        {
            newCur.fullName[i] = fullName[i];
            i++;
        }
        newCur.fullName[i] = '\0';

        if (addCurrency(&kiosks[kIdx], &newCur))
        {
            added++;
        }
    }
    fclose(fp);
    return added;
}

int loadTransactions(const char* filename, struct ExchangeKiosk kiosks[], int numKiosks)
{
    FILE* fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return -1;
    }
    int processed = 0;
    int kid;
    char iso[ISO_LEN];
    int dir;
    double amount;
    char line[256];
    fgets(line, sizeof(line), fp);

    while (fscanf(fp, "%d;%3s;%d;%lf", &kid, iso, &dir, &amount) == 4)
    {
        int kIdx = findKioskIndex(kid, kiosks, numKiosks);
        if (kIdx == -1)
            continue;

        int cIdx = findCurrencyIndex(iso, kiosks[kIdx].currencies, kiosks[kIdx].numCurrency);
        if (cIdx == -1)
            continue;

        if (handleTransaction(&kiosks[kIdx], cIdx, dir, amount))
        {
            processed++;
        }
    }
    fclose(fp);
    return processed;
}

void printReport(const char* filename, const struct ExchangeKiosk kiosks[], int numKiosks)
{
    FILE* fp = fopen(filename, "w");
    if (fp == NULL)
        return;

    for (int i = 0; i < numKiosks; i++)
    {
        printf("Kiosk # %d\n", kiosks[i].storeID);
        fprintf(fp, "Kiosk # %d\n", kiosks[i].storeID);

        printf("Commission Earned: %.2f\n", kiosks[i].profit);
        fprintf(fp, "Commission Earned: %.2f\n", kiosks[i].profit);

        printf("\nSummary:\n");
        fprintf(fp, "\nSummary:\n");

        printStats(&kiosks[i], stdout);
        printStats(&kiosks[i], fp);

        printf("--------------------------------------------------\n");
        fprintf(fp, "--------------------------------------------------\n");
    }
    fclose(fp);
}
