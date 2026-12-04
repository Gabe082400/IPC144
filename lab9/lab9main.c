#include "lab9.h"
#include <stdio.h>

int main(void)
{
    Kiosk kiosks[MAX_KIOSKS];
    int kioskCount;
    int choice;

    kioskCount = loadKiosks("kiosks.csv", kiosks);
    if (kioskCount <= 0)
    {
        return 1;
    }

    if (!loadCurrencies("currencies.txt", kiosks))
    {
        return 1;
    }

    if (!createTransFile())
    {
        return 1;
    }

    printTitle();

    while (1)
    {
        showMainMenu();
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                displayKioskInfo(kiosks, kioskCount);
                break;
            case 2:
                useKiosk(kiosks, kioskCount);
                break;
            case 3:
                addCurrency(kiosks, kioskCount);
                break;
            case 4:
                endOfDayReport(kiosks, kioskCount);
                if (transFile != NULL)
                {
                    fclose(transFile);
                }
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice, try again.\n");
        }
    }
}
