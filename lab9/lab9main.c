#include "lab9.h"

int main(void)
{
    Kiosk kiosks[MAX_KIOSKS];
    int kioskCount = 0;
    int ok = 1;

    if (!loadKiosks(kiosks, &kioskCount))
        ok = 0;
    if (ok && !loadCurrencies(kiosks, kioskCount))
        ok = 0;
    if (ok && !createTransFile())
        ok = 0;

    if (!ok)
    {
        return 1;
    }

    printTitle();
    int choice;
    while (1)
    {
        showMenu();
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
                if (transFile)
                    fclose(transFile);
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice, try again.\n");
        }
    }
}
