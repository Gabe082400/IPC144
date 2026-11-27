#include "lab8.h"

int main(void)
{
    struct ExchangeKiosk kiosks[10];
    int numKiosks = loadKiosks("kiosks.csv", kiosks, 10);
    if(numKiosks == 0)
    {
        printf("Failed to load kiosks\n");
        return 1;
    }

    loadCurrencies("currencies.txt", kiosks, numKiosks);

    int choice;
    while(1)
    {
        printf("\n1. Display Kiosk Information\n");
        printf("2. Process Transactions from File\n");
        printf("3. Exit\n");
        printf("Please enter your choice: ");
        scanf("%d", &choice);

        if(choice == 1)
        {
            for(int i = 0; i < numKiosks; i++)
            {
                displayKiosk(&kiosks[i]);
            }
        }
        else if(choice == 2)
        {
            char fname[100];
            printf("Enter transaction file name: ");
            scanf("%s", fname);
            int transCount = loadTransactions(fname, kiosks, 10);
            printf("%d transactions processed.\n", transCount);
        }
        else if(choice == 3)
        {
            break;
        }
        else
        {
            printf("Invalid choice\n");
        }
    }
    return 0;
}
