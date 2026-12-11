#include "project.h"
#include <string.h>

int loadMaleNames(struct BabyName list[], int maxSize)
{
    FILE *fp = fopen("malebabynames.csv", "r");
    if (fp == NULL)
    {
        printf("Cannot open malebabynames.csv\n");
        return 0;
    }

    int index = 0;
    int year, freq;
    char name[50];

    fscanf(fp, "%*[^\n]\n");

    while (index < maxSize && fscanf(fp, "%d,%49[^,],%d", &year, name, &freq) == 3)
    {
        list[index].year = year;
        strcpy(list[index].name, name);
        list[index].count = freq;
        index++;
    }
    fclose(fp);
    return index;
}

int loadFemaleNames(struct BabyName list[], int maxSize)
{
    FILE *fp = fopen("femalebabynames.csv", "r");
    if (fp == NULL)
    {
        printf("Cannot open femalebabynames.csv\n");
        return 0;
    }

    int index = 0;
    int year, freq;
    char name[50];

    fscanf(fp, "%*[^\n]\n");

    while (index < maxSize && fscanf(fp, "%d,%49[^,],%d", &year, name, &freq) == 3)
    {
        list[index].year = year;
        strcpy(list[index].name, name);
        list[index].count = freq;
        index++;
    }
    fclose(fp);
    return index;
}

int getValidYear(void)
{
    int year;
    int rc;
    while (1)
    {
        printf("Enter the Year: ");
        fflush(stdout);

        rc = scanf("%d", &year);

        if (rc != 1)
        {
            int ch;
            while ((ch = getchar()) != EOF && ch != '\n'){}
            printf("Number entered was invalid.  Number must be between 2015 to 2019 inclusive\n");
            printf("Please re-enter: ");
            fflush(stdout);
            continue;
        }

        if (year >= START_YEAR && year <= END_YEAR)
        {
            return year;
        }
        else
        {
            printf("Number entered was invalid.  Number must be between 2015 to 2019 inclusive\n");
            printf("Please re-enter: ");
            fflush(stdout);
        }
    }
}

void showMenu(void)
{
    printf("\nBaby Name Data Viewer\n");
    printf("1. number of babies\n");
    printf("2. top baby name\n");
    printf("3. histogram\n");
    printf("4. exit\n");
    printf("Enter your choice: ");
    fflush(stdout);
}

int findTopName(struct BabyName list[], int total, int year, char *outName, int *outCount)
{
    int maxNum = 0;
    int found = 0;
    for (int i = 0; i < total; i++)
    {
        if (list[i].year == year)
        {
            if (list[i].count > maxNum)
            {
                maxNum = list[i].count;
                strcpy(outName, list[i].name);
                *outCount = list[i].count;
                found = 1;
            }
        }
    }
    return found;
}

// 拿到一个名字，五年（2015~2019）各自的数量
void getNameCountByYear(struct BabyName list[], int total, const char *targetName, int out[5])
{
    for(int i = 0; i < 5; i++) out[i] = 0;
    for(int i = 0; i < total; i++)
    {
        if(strcmp(list[i].name, targetName) == 0)
        {
            int idx = list[i].year - START_YEAR;
            if(idx >= 0 && idx < 5)
            {
                out[idx] += list[i].count;
            }
        }
    }
}

// 退出时写 combined.txt
void writeCombinedFile(struct BabyName male[], int mTotal, struct BabyName female[], int fTotal)
{
    FILE *out = fopen("combined.txt", "w");
    if(out == NULL) return;
    // 
    for(int i = 0; i < mTotal; i++)
    {
        fprintf(out,"%d,%s,%d,M\n", male[i].year, male[i].name, male[i].count);
    }
    for(int i = 0; i < fTotal; i++)
    {
        fprintf(out,"%d,%s,%d,F\n", female[i].year, female[i].name, female[i].count);
    }
    fclose(out);
}
