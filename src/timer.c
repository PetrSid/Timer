#include "timer.h"

int menu()
{
    int seconds = 7500;
    return seconds;
}

void start_timer()
{
    my_Time* timer = (my_Time*)malloc(sizeof(my_Time));

    timer->seconds = menu();

    // Format Time
    timer->sec  = 0;
    timer->min  = 0;
    timer->hour = 0;
    
    while ((clock() / CLOCKS_PER_SEC) < timer->seconds){
        // Show: Format Time
        int seconds = timer->seconds - (clock() / CLOCKS_PER_SEC);
        show_time(timer, seconds);
    }
    free(timer);
}

void show_time(my_Time* mt, int seconds)
{
    int rem_time;

    mt->hour = seconds     / PerHour;
    rem_time = seconds     % PerHour;
    mt->min  = rem_time    / PerSec;
    mt->sec  = rem_time    % PerSec;

    printf("Timer\n"); // Format Time 00:00:00

    printf("%02d:",  mt->hour);
    printf("%02d:",  mt->min);
    printf("%02d\n", mt->sec);

    printf("--------#-------");

    printf("\x1b[2J");   // Очистить весь экран
    printf("\x1b[1;1H"); // Переместить курсор в верхний левый угол (1,1)
}