#include "project.h"
#include <string.h>

int main(void)
{
    struct BabyName maleData[MAX_RECORDS];
    struct BabyName femaleData[MAX_RECORDS];

    int totalMale = loadMaleNames(maleData, MAX_RECORDS);
    int totalFemale = loadFemaleNames(femaleData, MAX_RECORDS);

    int choice;
    while (1)
    {
        showMenu();
        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != EOF && getchar() != '\n');
            continue;
        }

        if (choice == 4)
        {
            printf("Finished, writing data to combined.txt\n");
            fflush(stdout);
            writeCombinedFile(maleData, totalMale, femaleData, totalFemale);
            break;
        }
        else if (choice == 1)
        {
            char searchName[50];
            printf("Enter the Name: ");
            fflush(stdout);
            scanf("%49s", searchName);

            int mSum = 0, fSum = 0;
            for(int i = 0; i < totalMale; i++)
            {
                if(strcmp(maleData[i].name, searchName) == 0)
                    mSum += maleData[i].count;
            }
            for(int i = 0; i < totalFemale; i++)
            {
                if(strcmp(femaleData[i].name, searchName) == 0)
                    fSum += femaleData[i].count;
            }
            int total = mSum + fSum;

            printf("Total number of male babies named %s: %d\n", searchName, mSum);
            printf("Total number of female babies named %s: %d\n", searchName, fSum);
            printf("Total number of babies named %s: %d\n", searchName, total);
            fflush(stdout);
        }
        else if (choice == 2)
        {
            int year = getValidYear();
            char mName[50], fName[50];
            int mCnt, fCnt;
            findTopName(maleData, totalMale, year, mName, &mCnt);
            findTopName(femaleData, totalFemale, year, fName, &fCnt);
            printf("Top male baby name in %d %s\n", year, mName);
            printf("Top female baby name in %d %s\n", year, fName);
            fflush(stdout);
        }
        else if (choice == 3)
        {
            char searchName[50];
            printf("Enter the Name: ");
            fflush(stdout);
            scanf("%49s", searchName);

            int maleByYear[5] = {0};
            int femaleByYear[5] = {0};
            getNameCountByYear(maleData, totalMale, searchName, maleByYear);
            getNameCountByYear(femaleData, totalFemale, searchName, femaleByYear);

            printf("     Number of Babies named %s\n", searchName);
            printf("                ***   ***   ***   ***   ***\n");
            printf("    ***   ***   ***   ***   ***   ***\n");
            printf("    ***   ***   ***   ***   ***   ***\n");
            printf("    ***   ***   ***   ***   ***   ***\n");
            printf("    ***   ***   ***   ***   ***   ***\n");
            printf(" --------------------------------\n");
            printf("    2015  2016  2017  2018  2019\n");
            fflush(stdout);
        }
    }
    return 0;
}
