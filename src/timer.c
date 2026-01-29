#include "timer.h"

#include <stdio.h>
#include <time.h>
#include <malloc.h>

//* ==========================================================================
//* PREPROCESSOR
//* ==========================================================================
#ifdef _WIN32
    #include <Windows.h>

    void Delay(int ms) {
        Sleep(ms);     // In Windows, Sleep operates in milliseconds.
    }
    void Clear() {
        // system("cls"); // clear stream output
    }
#elif defined(__unix__)
    #include <unistd.h>

    void Delay(int ms) {
        usleep(ms * MS_PER_SEC); // in Linux usleep works in microseconds, multiply by 1000 for milliseconds
    }
    void Clear() {
        printf("\x1b[2J");       // clear stream output
        printf("\x1b[1;1H");
    }
#endif
//* ==========================================================================

int errorCode = 0; // initialization of the Error_Code variable

int valid_time(int h, int m, int s) {
    int resuilt = (s >= 0 && s < 60) && (m >= 0 && m < 60) && (h >= 0 && h < 100); // checking time format
    return resuilt;
}

int menu()
{
    int seconds = 0;

    int sec  = 0;
    int min  = 0;
    int hour = 0;

    printf("Enter a Time: hh:mm:ss, To exit, press any symbol except numbers\n");

    scanf("%d", &hour);
    scanf("%d", &min);
    scanf("%d", &sec);

    while(!valid_time(hour, min, sec))
    {
        printf("Error please enter a real Time: hh:mm:ss\n");

        scanf("%d", &hour);
        scanf("%d", &min);
        scanf("%d", &sec);
    }

    // Set total time in seconds
    seconds += sec;
    seconds += (min * SEC_PER_MIN);
    seconds += (hour * SEC_PER_HOUR);

    return seconds;
}

void start_timer()
{
    my_Time* timer = (my_Time*)malloc(sizeof(my_Time));

    if(!timer)
    {
        // Error 
        printf("Error");
        errorCode = 1;
        return;
    }
    
    timer->seconds = menu();

    // Default init
    timer->sec  = 0;
    timer->min  = 0;
    timer->hour = 0;

    char line[] = "#----------";


    struct sn_time sn;

    sn.start_time = time(NULL);
    sn.now_time   = 0;

    while (time(NULL) - sn.start_time < timer->seconds) {

        sn.now_time = time(NULL) - sn.start_time;

        int time_pass = timer->seconds - sn.now_time;
        show_time(timer, time_pass, line);

        Delay(5);
    }
    free(timer);
}

void show_time(my_Time* mt, int time_pass, char line[])
{
    // Timer Output
    int rem_time;

    mt->hour = time_pass / SEC_PER_HOUR;
    rem_time = time_pass % SEC_PER_HOUR;
    mt->min  = rem_time  / SEC_PER_MIN;
    mt->sec  = rem_time  % SEC_PER_MIN;

    printf("Timer\n"); // Format Time 00:00:00

    printf("%02d:",  mt->hour);
    printf("%02d:",  mt->min);
    printf("%02d\n", mt->sec);


    // Line-Timer Output
    int length_line = 11;

    int get_index = INDEX_PER_PERCENT - (float)time_pass / mt->seconds * INDEX_PER_PERCENT;

    int index_line = 0;
    while(index_line < length_line)
    {
        printf("%c", line[index_line]);
        index_line++;
    }

    line[get_index]     = '#';
    line[get_index - 1] = '-';

    // Clear Screen
    Clear();
}