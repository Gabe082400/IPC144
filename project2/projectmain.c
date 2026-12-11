/*****************************************************************

    File: projectmain.c

    Author      : [Your Name]
    Seneca email: [Your Seneca email address]

    Compile (matrix): gcc -Wall project.c projectmain.c -o proj2
    Execute (matrix): ./proj2

***************************************************************/

// Optional: comment the next line if you are NOT using Visual Studio
// This has no side-effect on other compilers and can be left as-is:
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include "project.h"

int main(void)
{
    BabyName maleData[MAX_RECORDS];
    BabyName femaleData[MAX_RECORDS];
    int maleTotal;
    int femaleTotal;
    int choice;
    int running;

    maleTotal = readDataFile("malebabynames.csv", maleData);
    femaleTotal = readDataFile("femalebabynames.csv", femaleData);

    running = 1;
    while (running == 1)
    {
        choice = getMenuSelection();

        if (choice == 1)
        {
            optionCountName(maleData, maleTotal, femaleData, femaleTotal);
        }
        else if (choice == 2)
        {
            optionTopName(maleData, maleTotal, femaleData, femaleTotal);
        }
        else if (choice == 3)
        {
            optionHistogram(maleData, maleTotal, femaleData, femaleTotal);
        }
        else if (choice == 4)
        {
            optionWriteCombined(maleData, maleTotal, femaleData, femaleTotal);
            printf("Finished, writing data to combined.txt\n");
            running = 0;
        }
    }
    return 0;
}
