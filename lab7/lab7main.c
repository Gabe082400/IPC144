#include "lab7.h"
#include <stdio.h>

int main(void)
{
    int mainChoice;
    int kioskSel;
    int curChoice;
    int exchangeDir;
    double amt;
    struct Currency newCur;

    struct ExchangeKiosk kiosk1 = {12345, {}, {}, 0, 0.01, 0.0};
    struct Currency usd = {"USD", 0.73, "United States Dollar"};
    struct Currency mxn = {"MXN", 12.93, "Mexican Peso"};
    addCurrency(&kiosk1, &usd);
    addCurrency(&kiosk1, &mxn);

    struct ExchangeKiosk kiosk2 = {54321, {}, {}, 0, 0.015, 0.0};
    struct Currency eur = {"EUR", 0.64, "Euro"};
    addCurrency(&kiosk2, &eur);

    printf("IPC Currency Exchange Application =================================\n");

    while(1)
    {
        printf("\n1. Use Kiosk 1\n");
        printf("2. Use Kiosk 2\n");
        printf("3. Add Currency to Kiosk 1\n");
        printf("4. Add Currency to Kiosk 2\n");
        printf("5. Display Kiosk Information\n");
        printf("6. Exit\n");
        printf("Please enter your choice: ");
        scanf("%d", &mainChoice);

        if(mainChoice == 6)
        {
            printf("\nEnd of Day Report =================\n");
            printf("Kiosk # %d\n", kiosk1.storeID);
            printf("Commission Earned: %.2lf\n", kiosk1.profit);
            printf("Transaction Summary: ====================\n");
            printStats(&kiosk1);

            printf("\nKiosk # %d\n", kiosk2.storeID);
            printf("Commission Earned: %.2lf\n", kiosk2.storeID);
            printf("Transaction Summary: ====================\n");
            printStats(&kiosk2);
            break;
        }
        else if(mainChoice == 1 || mainChoice == 2)
        {
            struct ExchangeKiosk* activeKiosk;
            if(mainChoice == 1)
                activeKiosk = &kiosk1;
            else
                activeKiosk = &kiosk2;

            printf("\nWhich Currency Would you like to exchange?\n");
            displayKioskInfo(activeKiosk);
            printf("Please enter your choice: ");
            scanf("%d", &curChoice);
            curChoice--;

            if(curChoice <0 || curChoice >= activeKiosk->numCurrency)
            {
                printf("Invalid currency selection!\n");
                continue;
            }

            printf("\n1. exchange from %s to CAD\n", activeKiosk->currencies[curChoice].iso);
            printf("2. exchange from CAD to %s\n", activeKiosk->currencies[curChoice].iso);
            printf("Your choice (1 or 2): ");
            scanf("%d", &exchangeDir);

            if(exchangeDir != 1 && exchangeDir !=2)
            {
                printf("Invalid direction!\n");
                continue;
            }
            printf("Enter amount: $");
            scanf("%lf", &amt);
            if(amt <= 0)
            {
                printf("Amount must be positive!\n");
                continue;
            }
            handleTransaction(activeKiosk, curChoice, (exchangeDir ==1 ? 1 : 0), amt);
        }
        else if(mainChoice == 3 || mainChoice ==4)
        {
            struct ExchangeKiosk* target;
            if(mainChoice ==3) target = &kiosk1;
            else target = &kiosk2;

            printf("Enter iso: ");
            scanf("%s", newCur.iso);
            printf("Enter full name: ");
            scanf(" %[^\n]", newCur.fullName);
            printf("Enter rate: ");
            scanf("%lf", &newCur.rate);

            if(newCur.rate <=0)
            {
                printf("Invalid rate!\n");
                continue;
            }
            addCurrency(target, &newCur);
            printf("Currency added.\n");
        }
        else if(mainChoice ==5)
        {
            printf("\n");
            displayKioskInfo(&kiosk1);
            printf("\n");
            displayKioskInfo(&kiosk2);
        }
        else
        {
            printf("Invalid menu option, try again.\n");
        }
    }
    return 0;
}
