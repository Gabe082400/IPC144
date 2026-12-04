#include <stdio.h>
#include "lab8.h"

int main(void)
{
    struct ExchangeKiosk kiosks[MAX_KIOSKS];
    int numKiosks;

    // 加载 kiosks
    numKiosks = loadKiosks("kiosks.csv", kiosks, MAX_KIOSKS);
    if (numKiosks == -1)
    {
        printf("could not open kiosks.csv\n");
        return 1;
    }

    // 加载货币
    int currencyCount = loadCurrencies("currencies.txt", kiosks, numKiosks);
    if (currencyCount == -1)
    {
        printf("could not open currencies.txt\n");
        return 1;
    }

    // 打印标题 banner
    printf("IPC Currency Exchange Batch Application\n");
    printf("=======================================\n\n");

    int choice;
    do
    {
        printf("1. Display Kiosk Information\n");
        printf("2. Process Transactions from File\n");
        printf("3. Exit\n");
        printf("Please enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            for (int i = 0; i < numKiosks; i++)
            {
                displayKioskInfo(&kiosks[i]);
                printf("----------------------------------------\n");
            }
        }
        else if (choice == 2)
        {
            char fname[100];
            printf("Enter transaction file name: ");
            scanf("%s", fname);
            int res = loadTransactions(fname, kiosks, numKiosks);
            if (res == -1)
            {
                printf("could not open %s\n", fname);
            }
            else
            {
                printf("Processed %d transactions\n", res);
            }
        }
        else if (choice == 3)
        {
            printReport("endofday.txt", kiosks, numKiosks);
        }
        else
        {
            printf("Invalid choice, try again.\n");
        }
    } while (choice != 3);

    return 0;
}
