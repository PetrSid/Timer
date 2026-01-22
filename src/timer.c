#include "timer.h"

#include <stdio.h>
#include <time.h>
#include <malloc.h>

//+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+//
#ifdef _WIN32
    #include <Windows.h>

    void Delay(int ms) {
        Sleep(ms); // в Windows Sleep работает в миллисекундах
    }
    void Clear() {
        system("cls");
    }
#elif defined(__unix__)
    #include <unistd.h>

    void Delay(int ms) {
        usleep(ms * 1000); // в Linux usleep работает в микросекундах, умножаем на 1000 для миллисекунд
    }
    void Clear() {
        printf("\x1b[2J");
        printf("\x1b[1;1H");
    }
#endif
//+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+//

int errorCode = 0;


int menu()
{
    int seconds = 50;
    return seconds;
}

void start_timer()
{
    my_Time* timer = (my_Time*)malloc(sizeof(my_Time));

    // !timer(timer == null) |  timer(timer != null)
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

        // Windows func
        Delay(5);
    }
    free(timer);
}

void show_time(my_Time* mt, int time_pass, char line[])
{
    // Timer Output
    int rem_time;

    mt->hour = time_pass / PerHour;
    rem_time = time_pass % PerHour;
    mt->min  = rem_time  / PerSec;
    mt->sec  = rem_time  % PerSec;

    printf("Timer\n"); // Format Time 00:00:00

    printf("%02d:",  mt->hour);
    printf("%02d:",  mt->min);
    printf("%02d\n", mt->sec);


    // Line-Timer Output
    int length_line = 11;

    int get_index = PERCENT - (float)time_pass / mt->seconds * PERCENT;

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