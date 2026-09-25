#include <stdio.h>

// ---------------- 函数原型 + 注释（全部放在前面） ----------------
/*
Accepts: no arguments
Purpose: prompts user to enter a length measured in whole inches
Returns: the integer value entered by user
*/
int readLengthInInches();

/*
Accepts: an integer value representing total length in inches
Purpose: calculate the number of whole feet from inches
Returns: whole number of feet (integer)
*/
int numFeet(int lengthInInches);

/*
Accepts: an integer value for length measured in feet
Purpose: convert feet into whole yards
Returns: integer number of whole yards
*/
int numYards(int lengthInFeet);

/*
Accepts: integer total length in inches
Purpose: convert inches into meters
Returns: length in meters (double floating point value)
*/
double inchesToMeters(int lengthInInches);

/*
Accepts: total inches, whole feet, whole yards, length in meters
Purpose: prints all conversion results following the exact required format
Returns: nothing (void function)
*/
void printResults(int lengthInInches, int lengthInFeet, int lengthInYards, double lengthInMeters);


// ---------------- 函数定义（原型全部写完，才写定义） ----------------
int readLengthInInches()
{
    int length;
    printf("Please enter the length measurement to the nearest inch: ");
    scanf("%d", &length);
    return length;
}

int numFeet(int lengthInInches)
{
    return lengthInInches / 12;
}

int numYards(int lengthInFeet)
{
    return lengthInFeet / 3;
}

double inchesToMeters(int lengthInInches)
{
    return lengthInInches * 2.54 / 100.0;
}

void printResults(int lengthInInches, int lengthInFeet, int lengthInYards, double lengthInMeters)
{
    // ⚠️ Important: recalculate yards/feet/inches from raw total inches
    int yards = lengthInInches / 36;
    int remaining = lengthInInches % 36;
    int feet = remaining / 12;
    int inches = remaining % 12;

    printf("Total length: %d\n", lengthInInches);
    printf("Length rounded to number of feet: %d\n", lengthInFeet);
    printf("Length rounded to number of yards: %d\n", lengthInYards);
    printf("Total length (imperial): %dy %d' %d\"\n", yards, feet, inches);
    printf("Total length (metric): %.2f m\n", lengthInMeters);
}


// ---------------- main() 主程序 ----------------
int main(void)
{
    int inchesInput;
    int feetResult;
    int yardsResult;
    double meterResult;

    // print title
    printf("Imperial Length Measurement Converter\n");

    // call function 1 get input
    inchesInput = readLengthInInches();

    // calculate conversions
    feetResult = numFeet(inchesInput);
    yardsResult = numYards(feetResult);
    meterResult = inchesToMeters(inchesInput);

    // print all outputs
    printResults(inchesInput, feetResult, yardsResult, meterResult);

    return 0;
}
