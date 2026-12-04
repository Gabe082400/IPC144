#include "lab9.h"
#include <string.h>
#include <ctype.h>

FILE* transFile = NULL;

void printTitle(void)
{
    printf("IPC Currency Exchange Application\n");
    printf("=================================\n\n");
}

void showMenu(void)
{
    printf("1. Display Kiosk Information\n");
    printf("2. Use Kiosk\n");
    printf("3. Add Currency\n");
    printf("4. Exit\n");
    printf("Please enter your choice: ");
}

int loadKiosks(Kiosk kiosks[], int* count)
{
    FILE* fp = fopen("kiosks.csv", "r");
    if (!fp)
    {
        printf("could not open kiosks.csv\n");
        return 0;
    }
    char header[100];
    fgets(header, sizeof(header), fp); // 跳过表头

    *count = 0;
    while (*count < MAX_KIOSKS && fscanf(fp, "%d,%lf",
        &kiosks[*count].id,
        &kiosks[*count].commissionRate) == 2)
    {
        kiosks[*count].currencyCount = 0;
        kiosks[*count].totalIn = 0.0;
        kiosks[*count].totalOut = 0.0;
        (*count)++;
    }
    fclose(fp);
    return 1;
}

int loadCurrencies(Kiosk kiosks[], int kioskCount)
{
    FILE* fp = fopen("currencies.txt", "r");
    if (!fp)
    {
        printf("could not open currencies.txt\n");
        return 0;
    }
    char header[200];
    fgets(header, sizeof(header), fp); // 跳过表头

    int kid;
    char iso[4];
    char name[50];
    double rate;
    while (fscanf(fp, "%d|%3[^|]|%49[^|]|%lf", &kid, iso, name, &rate) == 4)
    {
        // 找到对应 kiosk
        int k;
        for (k = 0; k < kioskCount; k++)
        {
            if (kiosks[k].id == kid && kiosks[k].currencyCount < MAX_CURRENCY)
            {
                strcpy(kiosks[k].currencies[kiosks[k].currencyCount].iso, iso);
                strcpy(kiosks[k].currencies[kiosks[k].currencyCount].fullName, name);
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
    if (!transFile)
    {
        printf("could not open %s\n", fname);
        return 0;
    }
    fprintf(transFile, "kiosk_id;currency_iso;direction;amount\n");
    return 1;
}

void displayKioskInfo(Kiosk kiosks[], int count)
{
    int i, c;
    for (i = 0; i < count; i++)
    {
        printf("Kiosk #%d\n", kiosks[i].id);
        printf("Supported currencies: ");
        for (c = 0; c < kiosks[i].currencyCount; c++)
        {
            printf("%s ", kiosks[i].currencies[c].iso);
        }
        printf("\nTotal In: %.2lf, Total Out: %.2lf\n\n",
            kiosks[i].totalIn, kiosks[i].totalOut);
    }
}

int selectKiosk(Kiosk kiosks[], int count)
{
    int i;
    for (i = 0; i < count; i++)
    {
        printf("%d. #%d - ", i + 1, kiosks[i].id);
        for (int c = 0; c < kiosks[i].currencyCount; c++)
        {
            printf("%s ", kiosks[i].currencies[c].iso);
        }
        printf("\n");
    }
    int sel;
    printf("Choose Kiosk (1 - %d): ", count);
    scanf("%d", &sel);
    return sel - 1;
}

void useKiosk(Kiosk kiosks[], int count)
{
    int idx = selectKiosk(kiosks, count);
    if (idx < 0 || idx >= count)
    {
        printf("Invalid kiosk selection.\n");
        return;
    }
    Kiosk* kp = &kiosks[idx];

    char iso[4];
    int found, cIndex = -1;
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
                cIndex = c;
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
        kp->totalIn += amount * kp->currencies[cIndex].rate;
    }
    fprintf(transFile, "%d;%s;%c;%.2lf\n", kp->id, iso, yn, amount);
    fflush(transFile);
}

void addCurrency(Kiosk kiosks[], int count)
{
    int idx = selectKiosk(kiosks, count);
    if (idx < 0 || idx >= count)
    {
        printf("Invalid kiosk selection.\n");
        return;
    }
    Kiosk* kp = &kiosks[idx];
    if (kp->currencyCount >= MAX_CURRENCY)
    {
        printf("This kiosk cannot add more currencies.\n");
        return;
    }

    char iso[4];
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

    char fullName[50];
    double rate;
    printf("Enter the currency's full name: ");
    scanf(" %49[^\n]", fullName);
    printf("Enter the exchange rate: ");
    scanf("%lf", &rate);

    strcpy(kp->currencies[kp->currencyCount].iso, iso);
    strcpy(kp->currencies[kp->currencyCount].fullName, fullName);
    kp->currencies[kp->currencyCount].rate = rate;
    kp->currencyCount++;

    // append to currencies.txt
    FILE* fp = fopen("currencies.txt", "a");
    if (fp)
    {
        fprintf(fp, "%d|%s|%s|%.2lf\n", kp->id, iso, fullName, rate);
        fclose(fp);
    }
}

void endOfDayReport(Kiosk kiosks[], int count)
{
    printf("\n===== End of Day Report =====\n");
    for (int i = 0; i < count; i++)
    {
        printf("Kiosk #%d | In: %.2lf | Out: %.2lf\n",
            kiosks[i].id, kiosks[i].totalIn, kiosks[i].totalOut);
    }
    printf("=============================\n");
}
