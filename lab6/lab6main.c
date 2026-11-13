#include <stdio.h>
#include "lab6.h"

int main(void)
{
    struct Currency usd = {"United States Dollars", "USD", 0.71};

    int choice;
    double amount;
    double cadVal;
    double foreignVal;

    int h, fi, twen, te, f, too, loo;
    int q, d, n;
    int dol, cen;

    printf("IPC Currency Exchange Machine\n=============================\n");

    do
    {
        printf("1) exchange from %s to CAD\n", usd.iso);
        printf("2) exchange from CAD to %s\n", usd.iso);
        printf("Your choice (1 or 2): ");
        scanf("%d", &choice);

        if (choice != 1 && choice != 2)
        {
            printf("That was not a valid option\n");
        }
    } while (choice != 1 && choice != 2);

    printf("Enter Amount: $");
    scanf("%lf", &amount);

    if (choice == 1)
    {
        cadVal = toCAD(&usd, amount);
        printf("Converting %s to Canadian Dollars\n", usd.name);
        printf("$%.2f %s is $%.2f CAD\n", amount, usd.iso, cadVal);

        getDollarsAndCents(cadVal, &dol, &cen);
        getBills(dol, &h, &fi, &twen, &te, &f, &too, &loo);
        makeChange(cen, &q, &d, &n);

        printf("Your money has been dispensed in the following denominations:\n");
        printf("Hundreds: %d\n", h);
        printf("Fifties : %d\n", fi);
        printf("Twenties: %d\n", twen);
        printf("Tens    : %d\n", te);
        printf("Fives   : %d\n", f);
        printf("Toonies : %d\n", too);
        printf("Loonies : %d\n", loo);
        printf("Quarters: %d\n", q);
        printf("Dimes   : %d\n", d);
        printf("Nickels : %d\n", n);
    }
    else
    {
        foreignVal = fromCAD(&usd, amount);
        printf("Converting Canadian Dollars to %s\n", usd.name);
        printf("$%.2f CAD is $%.2f %s\n", amount, foreignVal, usd.iso);
        printf("Traveller's cheque has been dispensed.\n");
    }

    printf("Have a good day!\n");
    return 0;
}
