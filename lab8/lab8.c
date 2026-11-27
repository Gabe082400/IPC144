#include "lab8.h"
#include <string.h>

void displayKiosk(struct ExchangeKiosk* k)
{
    int i;
    printf("Kiosk #%d\n", k->storeID);
    printf("Commission rate: %.2f%%\n", k->commission);
    printf("Profit: %.2f\n", k->profit);
    printf("Available Currencies:\n");
    for(i = 0; i < k->numCurrency; i++)
    {
        printf("%s (%s) rate: %.4f\n", k->currencies[i].iso, k->currencies[i].fullName, k->currencies[i].rate);
    }
    printf("----------------------------------------\n");
}

int loadKiosks(const char* filename, struct ExchangeKiosk kiosks[], int maxKiosks)
{
    FILE* fp = fopen(filename, "r");
    if(fp == NULL)
    {
        printf("could not open %s\n", filename);
        return 0;
    }
    char line[256];
    fgets(line, sizeof(line), fp);

    int storeId;
    double comm;
    int count = 0;
    while(fscanf(fp, "%d,%lf", &storeId, &comm) == 2 && count < maxKiosks)
    {
        kiosks[count].storeID = storeId;
        kiosks[count].commission = comm;
        kiosks[count].numCurrency = 0;
        kiosks[count].profit = 0.0;
        count++;
    }
    fclose(fp);
    return count;
}

void loadCurrencies(const char* filename, struct ExchangeKiosk kiosks[], int kioskCount)
{
    FILE* fp = fopen(filename, "r");
    if(fp == NULL)
    {
        printf("could not open %s\n", filename);
        return;
    }
    char line[256];
    fgets(line, sizeof(line), fp);

    int kId;
    char iso[10];
    char full[50];
    double rate;
    while(fscanf(fp, "%d|%[^|]|%[^|]|%lf", &kId, iso, full, &rate) == 4)
    {
        int found = -1;
        for(int i = 0; i < kioskCount; i++)
        {
            if(kiosks[i].storeID == kId)
            {
                found = i;
                break;
            }
        }
        if(found == -1)
            continue;

        int c = kiosks[found].numCurrency;
        strcpy(kiosks[found].currencies[c].iso, iso);
        strcpy(kiosks[found].currencies[c].fullName, full);
        kiosks[found].currencies[c].rate = rate;
        kiosks[found].numCurrency++;
    }
    fclose(fp);
}

int loadTransactions(const char* filename, struct ExchangeKiosk kiosks[], int maxKiosks)
{
    FILE* fp = fopen(filename, "r");
    if(fp == NULL)
    {
        printf("could not open %s\n", filename);
        return 0;
    }
    char line[256];
    fgets(line, sizeof(line), fp);

    int count = 0;
    while(fgets(line, sizeof(line), fp) != NULL)
    {
        int kioskId, direction;
        char iso[10];
        double amount;
        if(sscanf(line, "%d|%[^|]|%d|%lf", &kioskId, iso, &direction, &amount) != 4)
        {
            continue;
        }

        int found = -1;
        for(int i = 0; i < maxKiosks; i++)
        {
            if(kiosks[i].storeID == kioskId)
            {
                found = i;
                break;
            }
        }
        if(found == -1)
            continue;

        int currencyIdx = -1;
        for(int i = 0; i < kiosks[found].numCurrency; i++)
        {
            if(strcmp(kiosks[found].currencies[i].iso, iso) == 0)
            {
                currencyIdx = i;
                break;
            }
        }
        if(currencyIdx == -1)
            continue;

        double cadAmount;
        if(direction == 1)
        {
            cadAmount = amount / kiosks[found].currencies[currencyIdx].rate;
        }
        else
        {
            cadAmount = amount;
        }
        double commission = cadAmount * kiosks[found].commission / 100.0;
        kiosks[found].profit += commission;
        count++;
    }

    fclose(fp);
    return count;
}
