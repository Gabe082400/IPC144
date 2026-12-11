/*****************************************************************

    File: project.c

    Author      : [Your Name]
    Seneca email: [Your Seneca email address]

    Compile (matrix): gcc -Wall project.c projectmain.c -o proj2
    Execute (matrix): ./proj2

***************************************************************/

// Optional: comment the next line if you are NOT using Visual Studio
// This has no side-effect on other compilers and can be left as-is:
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "project.h"

/**
 * readDataFile
 * reads csv file, skips header line, fill array, return record count
 */
int readDataFile(const char fileName[], BabyName arr[])
{
    FILE* file;
    char line[200];
    int count;
    int result;

    count = 0;
    file = fopen(fileName, "r");

    if (file == NULL)
    {
        result = 0;
    }
    else
    {
        // skip header
        fgets(line, 200, file);

        while (count < MAX_RECORDS && fgets(line, 200, file) != NULL)
        {
            int y, freq;
            char n[NAME_MAX + 1];
            sscanf(line, "%d,%[^,],%d", &y, n, &freq);

            arr[count].year = y;
            strcpy(arr[count].name, n);
            arr[count].frequency = freq;
            count++;
        }
        fclose(file);
        result = count;
    }
    return result;
}

/**
 * nameIsSame
 * case-insensitive compare two names, return 1 if match, else 0
 */
int nameIsSame(const char a[], const char b[])
{
    int match;
    int i;
    int lenA;
    int lenB;

    match = 1;
    lenA = strlen(a);
    lenB = strlen(b);

    if (lenA != lenB)
    {
        match = 0;
    }
    else
    {
        i = 0;
        while (i < lenA && match == 1)
        {
            if (tolower(a[i]) != tolower(b[i]))
            {
                match = 0;
            }
            i++;
        }
    }
    return match;
}

/**
 * getMenuSelection
 * get valid menu choice 1~4
 */
int getMenuSelection(void)
{
    int choice;
    int valid;

    valid = 0;
    while (valid == 0)
    {
        printf("\nBaby Name Data Viewer\n");
        printf("1. number of babies\n");
        printf("2. top baby name\n");
        printf("3. histogram\n");
        printf("4. exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= 4)
        {
            valid = 1;
        }
        else
        {
            printf("Invalid choice, please try again.\n");
        }
    }
    return choice;
}

/**
 * getValidYear
 * get year between 2015 and 2019 inclusive
 */
int getValidYear(void)
{
    int year;
    int ok;

    ok = 0;
    while (ok == 0)
    {
        printf("Enter the Year: ");
        scanf("%d", &year);

        if (year >= 2015 && year <= 2019)
        {
            ok = 1;
        }
        else
        {
            printf("Number entered was invalid.  Number must be between 2015 to 2019 inclusive\n");
            printf("Please re-enter: ");
        }
    }
    return year;
}

/**
 * optionCountName
 * Option 1: input a name, sum male and female frequency
 */
void optionCountName(const BabyName male[], int maleCount, const BabyName female[], int femaleCount)
{
    char target[NAME_MAX + 1];
    int i;
    int totalMale;
    int totalFemale;

    totalMale = 0;
    totalFemale = 0;

    printf("Enter name to search: ");
    scanf("%s", target);

    i = 0;
    while (i < maleCount)
    {
        if (nameIsSame(male[i].name, target))
        {
            totalMale = totalMale + male[i].frequency;
        }
        i++;
    }

    i = 0;
    while (i < femaleCount)
    {
        if (nameIsSame(female[i].name, target))
        {
            totalFemale = totalFemale + female[i].frequency;
        }
        i++;
    }

    printf("Name: %s\n", target);
    printf("Total male: %d\n", totalMale);
    printf("Total female: %d\n", totalFemale);
    printf("Grand total: %d\n", totalMale + totalFemale);
}

/**
 * optionTopName
 * Option 2: find highest frequency male and female name for a given year
 */
void optionTopName(const BabyName male[], int maleCount, const BabyName female[], int femaleCount)
{
    int year;
    int i;

    int maxMaleFreq;
    char topMaleName[NAME_MAX + 1];

    int maxFemaleFreq;
    char topFemaleName[NAME_MAX + 1];

    year = getValidYear();

    maxMaleFreq = -1;
    i = 0;
    while (i < maleCount)
    {
        if (male[i].year == year)
        {
            if (male[i].frequency > maxMaleFreq)
            {
                maxMaleFreq = male[i].frequency;
                strcpy(topMaleName, male[i].name);
            }
        }
        i++;
    }

    maxFemaleFreq = -1;
    i = 0;
    while (i < femaleCount)
    {
        if (female[i].year == year)
        {
            if (female[i].frequency > maxFemaleFreq)
            {
                maxFemaleFreq = female[i].frequency;
                strcpy(topFemaleName, female[i].name);
            }
        }
        i++;
    }

    printf("Top male name in %d: %s, frequency: %d\n", year, topMaleName, maxMaleFreq);
    printf("Top female name in %d: %s, frequency: %d\n", year, topFemaleName, maxFemaleFreq);
}

/**
 * optionHistogram
 * Option3: simple histogram for one year's top names
 */
void optionHistogram(const BabyName male[], int maleCount, const BabyName female[], int femaleCount)
{
    int year;
    int i;
    int maxMaleFreq;
    char topMaleName[NAME_MAX + 1];
    int maxFemaleFreq;
    char topFemaleName[NAME_MAX + 1];
    int barLen;

    year = getValidYear();

    maxMaleFreq = -1;
    i = 0;
    while (i < maleCount)
    {
        if (male[i].year == year && male[i].frequency > maxMaleFreq)
        {
            maxMaleFreq = male[i].frequency;
            strcpy(topMaleName, male[i].name);
        }
        i++;
    }

    maxFemaleFreq = -1;
    i = 0;
    while (i < femaleCount)
    {
        if (female[i].year == year && female[i].frequency > maxFemaleFreq)
        {
            maxFemaleFreq = female[i].frequency;
            strcpy(topFemaleName, female[i].name);
        }
        i++;
    }

    printf("\nHistogram for %d\n", year);
    printf("%s: ", topMaleName);
    barLen = maxMaleFreq / 100;
    while (barLen > 0)
    {
        printf("*");
        barLen--;
    }
    printf("\n");

    printf("%s: ", topFemaleName);
    barLen = maxFemaleFreq / 100;
    while (barLen > 0)
    {
        printf("*");
        barLen--;
    }
    printf("\n");
}

/**
 * optionWriteCombined
 * Option4: write combined data into combined.txt
 */
void optionWriteCombined(const BabyName male[], int maleCount, const BabyName female[], int femaleCount)
{
    FILE* out;
    int i;

    out = fopen("combined.txt", "w");
    if (out != NULL)
    {
        fprintf(out, "Year,Name,Gender,Frequency\n");

        i = 0;
        while (i < maleCount)
        {
            fprintf(out, "%d,%s,M,%d\n", male[i].year, male[i].name, male[i].frequency);
            i++;
        }

        i = 0;
        while (i < femaleCount)
        {
            fprintf(out, "%d,%s,F,%d\n", female[i].year, female[i].name, female[i].frequency);
            i++;
        }
        fclose(out);
    }
}
