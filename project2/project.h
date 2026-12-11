/***********************************************************************
File: project.h

Author      : [Your Name]
Seneca email: [Your Seneca email address]

Compile (matrix): gcc -Wall project.c projectmain.c -o proj2
Execute (matrix): ./proj2
***********************************************************************/
#ifndef SCPA_PROJECT2_H
#define SCPA_PROJECT2_H

// ---------------------------------------
// Macros
// ---------------------------------------
#define MAX_RECORDS 1000
#define NAME_MAX 12

// ---------------------------------------
// Structure(s)
// ---------------------------------------
typedef struct BabyName
{
    int year;
    char name[NAME_MAX + 1];
    int frequency;
} BabyName;

// ---------------------------------------
// Prototypes
// ---------------------------------------
int readDataFile(const char fileName[], BabyName arr[]);
int nameIsSame(const char a[], const char b[]);
int getMenuSelection(void);
int getValidYear(void);
void optionCountName(const BabyName male[], int maleCount, const BabyName female[], int femaleCount);
void optionTopName(const BabyName male[], int maleCount, const BabyName female[], int femaleCount);
void optionHistogram(const BabyName male[], int maleCount, const BabyName female[], int femaleCount);
void optionWriteCombined(const BabyName male[], int maleCount, const BabyName female[], int femaleCount);

#endif // !SCPA_PROJECT2_H

