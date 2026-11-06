/*
 * Project 1: ASCII Art Train
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// get valid number of train cars 0-5
int get_valid_cars(void)
{
    int cars = -1;
    int keep_reading = 1;
    while (keep_reading == 1)
    {
        printf("Number of train cars: ");
        scanf("%d", &cars);
        if (cars >= 0 && cars <= 5)
        {
            keep_reading = 0;
        }
        else
        {
            printf("Error: value must be between 0 and 5 inclusive.\n");
        }
    }
    return cars;
}

// read and validate direction L/R
char get_valid_direction(void)
{
    char dir = ' ';
    char dummy;
    int keep_reading = 1;
    while (keep_reading == 1)
    {
        printf("Direction (L/R): ");
        scanf(" %c", &dir);
        if (dir == 'l' || dir == 'L')
        {
            dir = 'L';
            keep_reading = 0;
        }
        else if (dir == 'r' || dir == 'R')
        {
            dir = 'R';
            keep_reading = 0;
        }
        else
        {
            printf("Error: direction must be L or R.\n");
            // clear leftover newline
            scanf("%c", &dummy);
        }
    }
    return dir;
}

// return random window count 0-4
int get_window_count(void)
{
    int win;
    win = rand() % 5;
    return win;
}

// print one line of a train car
void print_car_line(int line_num, int windows)
{
    if (line_num == 0)
    {
        printf(" _______");
    }
    else if (line_num == 1)
    {
        int w;
        printf("|");
        for (w = 0; w < windows; w++)
        {
            printf("[]");
        }
        for (w = windows; w < 4; w++)
        {
            printf("  ");
        }
        printf(" |");
    }
    else if (line_num == 2)
    {
        printf("|_______|");
    }
    else if (line_num == 3)
    {
        printf(" o o o o ");
    }
}

// print one line of engine, L or R
void print_engine_line(int line_num, char dir)
{
    if (dir == 'R')
    {
        // engine facing right
        if (line_num == 0)
        {
            printf("    ____");
        }
        else if (line_num == 1)
        {
            printf("   |DD|____T_");
        }
        else if (line_num == 2)
        {
            printf(" <_|_____|_ |");
        }
        else if (line_num == 3)
        {
            printf("\\oo-@-@-@    ");
        }
    }
    else // engine facing left
    {
        if (line_num == 0)
        {
            printf(" ____");
        }
        else if (line_num == 1)
        {
            printf("_T____|DD|   ");
        }
        else if (line_num == 2)
        {
            printf("> |_____| _|   ");
        }
        else if (line_num == 3)
        {
            printf("/oo-@-@-@    ");
        }
    }
}

// print smoke above chimney
void print_smoke(char dir, int car_count)
{
    int smokeLen = rand() % 4 + 2;
    int i;
    if (dir == 'R')
    {
        int spaceCount = car_count * 7 + 7;
        for(i = 0; i < spaceCount; i++){
            printf(" ");
        }
        for(i=0; i<smokeLen; i++){
            printf("o~");
        }
    }
    else
    {
        printf("   ");
        for(i=0; i<smokeLen; i++){
            printf("~o");
        }
    }
    printf("\n");
}

// print one full row of the train
void print_train_line(int line_num, int car_count, char dir, int windows[])
{
    int i;
    if (dir == 'R')
    {
        // engine at end
        for (i = 0; i < car_count; i++)
        {
            print_car_line(line_num, windows[i]);
        }
        print_engine_line(line_num, dir);
    }
    else
    {
        // engine at front
        print_engine_line(line_num, dir);
        for (i = 0; i < car_count; i++)
        {
            print_car_line(line_num, windows[i]);
        }
    }
    printf("\n");
}

// build and print full train
void draw_train(int car_count, char dir)
{
    int windows[5];
    int line;
    int i;
    for (i = 0; i < car_count; i++)
    {
        windows[i] = get_window_count();
    }

    print_smoke(dir, car_count);

    for (line = 0; line < 4; line++)
    {
        print_train_line(line, car_count, dir, windows);
    }
}

int main(void)
{
    int num_cars;
    char direction;
    srand((unsigned int)time(NULL));

    num_cars = get_valid_cars();
    direction = get_valid_direction();
    draw_train(num_cars, direction);

    return 0;
}
