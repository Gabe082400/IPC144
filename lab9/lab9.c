#include "lab9.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

FILE* transFile = NULL;

void printTitle(void)
{
    printf("IPC Currency Exchange Application\n");
    printf("=================================\n\n");
}

void showMainMenu(void)
{
    printf("1. Display Kiosk Information\n");
    printf("2. Use Kiosk\n");
    printf("3. Add Currency\n");
    printf("4. Exit\n");
    printf("Please enter your choice: ");
}

int loadKiosks(const char* filename, Kiosk kiosks[])
{
    FILE* fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("could not open %s\n", filename);
        return 0;
    }

    int count = 0;
    while (count < MAX_KIOSKS && fscanf(fp, "%d", &kiosks[count].id) == 1)
    {
        kiosks[count].currencyCount = 0;
        kiosks[count].totalIn = 0.0;
        kiosks[count].totalOut = 0.0;
        count++;
    }
    fclose(fp);
    return count;
}

int loadCurrencies(const char* filename, Kiosk kiosks[])
{
    FILE* fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("could not open %s\n", filename);
        return 0;
    }

    int kid;
    char iso[ISO_LEN + 1];
    char name[50];
    double rate;

    while (fscanf(fp, "%d,%3s,%49[^,],%lf", &kid, iso, name, &rate) == 4)
    {
        for (int k = 0; k < MAX_KIOSKS; k++)
        {
            if (kiosks[k].id == kid && kiosks[k].currencyCount < MAX_CURRENCY)
            {
                strcpy(kiosks[k].currencies[kiosks[k].currencyCount].iso, iso);
                strcpy(kiosks[k].currencies[kiosks[k].currencyCount].name, name);
                kiosks[k].currencies[kiosks[k].currencyCount].rate = rate;
                kiosks[k].currencyCount++;
                break;
            }
        }
    }
    fclose(fp);
    return 1;
}

int createTransFile(void)
{
    char month[30];
    int day, year;
    char fname[100];

    printf("Enter the current date\n");
    printf("Month: ");
    scanf("%29s", month);
    printf("Day  : ");
    scanf("%d", &day);
    printf("Year : ");
    scanf("%d", &year);

    sprintf(fname, "%s-%02d-%d.txt", month, day, year);

    transFile = fopen(fname, "w");
    if (transFile == NULL)
    {
        printf("could not open %s\n", fname);
        return 0;
    }
    fprintf(transFile, "kiosk_id;currency_iso;direction;amount\n");
    return 1;
}

void displayKioskInfo(Kiosk kiosks[], int kioskCount)
{
    for (int i = 0; i < kioskCount; i++)
    {
        printf("Kiosk #%d\n", kiosks[i].id);
        printf("Supported currencies: ");
        for (int c = 0; c < kiosks[i].currencyCount; c++)
        {
            printf("%s ", kiosks[i].currencies[c].iso);
        }
        printf("\nTotal In: %.2lf, Total Out: %.2lf\n\n",
               kiosks[i].totalIn, kiosks[i].totalOut);
    }
}

int selectKiosk(Kiosk kiosks[], int kioskCount)
{
    for (int i = 0; i < kioskCount; i++)
    {
        printf("%d. #%d - ", i + 1, kiosks[i].id);
        for (int c = 0; c < kiosks[i].currencyCount; c++)
        {
            printf("%s ", kiosks[i].currencies[c].iso);
        }
        printf("\n");
    }
    int choice;
    printf("Choose Kiosk (1 - %d): ", kioskCount);
    scanf("%d", &choice);
    return choice - 1;
}

int useKiosk(Kiosk kiosks[], int kioskCount)
{
    int idx = selectKiosk(kiosks, kioskCount);
    if (idx < 0 || idx >= kioskCount)
    {
        printf("Invalid kiosk selection.\n");
        return 0;
    }
    Kiosk* kp = &kiosks[idx];

    char iso[ISO_LEN + 1];
    int found;
    do
    {
        found = 0;
        printf("Please enter the ISO of the currency you wish to exchange: ");
        scanf("%3s", iso);
        for (int c = 0; c < kp->currencyCount; c++)
        {
            if (strcmp(kp->currencies[c].iso, iso) == 0)
            {
                found = 1;
                break;
            }
        }
        if (!found)
        {
            printf("ISO not available for this kiosk, try again.\n");
        }
    } while (!found);

    char yn;
    do
    {
        printf("Are you converting from CAD to %s? (Y/N): ", iso);
        scanf(" %c", &yn);
        yn = (char)toupper(yn);
    } while (yn != 'Y' && yn != 'N');

    double amount;
    printf("How much would you like to exchange: ");
    scanf("%lf", &amount);

    if (yn == 'Y')
    {
        kp->totalOut += amount;
    }
    else
    {
        kp->totalIn += amount;
    }

    fprintf(transFile, "%d;%s;%c;%.2lf\n", kp->id, iso, yn, amount);
    fflush(transFile);
    return 1;
}

int addCurrency(Kiosk kiosks[], int kioskCount)
{
    int idx = selectKiosk(kiosks, kioskCount);
    if (idx < 0 || idx >= kioskCount)
    {
        printf("Invalid kiosk selection.\n");
        return 0;
    }
    Kiosk* kp = &kiosks[idx];

    if (kp->currencyCount >= MAX_CURRENCY)
    {
        printf("This kiosk cannot hold more currencies.\n");
        return 0;
    }

    char iso[ISO_LEN + 1];
    int exists;
    do
    {
        exists = 0;
        printf("Enter the 3-character ISO: ");
        scanf("%3s", iso);
        for (int c = 0; c < kp->currencyCount; c++)
        {
            if (strcmp(kp->currencies[c].iso, iso) == 0)
            {
                exists = 1;
                printf("This ISO already exists, try again.\n");
                break;
            }
        }
    } while (exists);

    char name[50];
    double rate;
    printf("Enter the currency's full name: ");
    scanf(" %49[^\n]", name);
    printf("Enter the exchange rate: ");
    scanf("%lf", &rate);

    strcpy(kp->currencies[kp->currencyCount].iso, iso);
    strcpy(kp->currencies[kp->currencyCount].name, name);
    kp->currencies[kp->currencyCount].rate = rate;
    kp->currencyCount++;

    FILE* fp = fopen("currencies.txt", "a");
    if (fp != NULL)
    {
        fprintf(fp, "%d,%s,%s,%.2lf\n", kp->id, iso, name, rate);
        fclose(fp);
    }
    return 1;
}

void endOfDayReport(Kiosk kiosks[], int kioskCount)
{
    printf("\n===== End of Day Report =====\n");
    for (int i = 0; i < kioskCount; i++)
    {
        printf("Kiosk #%d | In: %.2lf | Out: %.2lf\n",
               kiosks[i].id, kiosks[i].totalIn, kiosks[i].totalOut);
    }
    printf("============================\n");
}
