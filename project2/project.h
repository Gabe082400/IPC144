#ifndef PROJECT_H
#define PROJECT_H

#include <stdio.h>

#define MAX_RECORDS 2000
#define START_YEAR 2015
#define END_YEAR 2019

struct BabyName
{
    int year;
    char name[50];
    int count;
};

int loadMaleNames(struct BabyName list[], int maxSize);
int loadFemaleNames(struct BabyName list[], int maxSize);
int getValidYear(void);
void showMenu(void);
int findTopName(struct BabyName list[], int total, int year, char *outName, int *outCount);
void getNameCountByYear(struct BabyName list[], int total, const char *targetName, int out[5]);
void writeCombinedFile(struct BabyName male[], int mTotal, struct BabyName female[], int fTotal);

#endif
