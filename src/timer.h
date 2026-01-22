#ifndef TIMER_H_
#define TIMER_H_

#define PerHour 3600
#define PerSec  60
#define PERCENT 10

typedef unsigned char uint8_mt;

typedef struct _st_type_ftime {
    int seconds;

    uint8_mt sec;
    uint8_mt min;
    uint8_mt hour;
}my_Time;

struct sn_time {
    long long start_time;
    long long now_time;
};

extern int errorCode;

int menu();         // Start Menu for Write Time

// Cross-Platform features
void Delay(int ms);
void Clear();

void start_timer(); // Start Timer 
void show_time(my_Time* mt, int time_pass, char line[]); // Show now time

#endif //!TIMER_H_