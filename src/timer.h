#ifndef TIMER_H_
#define TIMER_H_

// Time Constants
#define MS_PER_SEC      1000    // ms per sec
#define SEC_PER_MIN     60      // seconds per min
#define SEC_PER_HOUR    3600    // seconds per hour

// Index Scaling
#define INDEX_PER_PERCENT  10   // 100% time = 10 first EL in array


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


extern int errorCode; // Variable Error_Code for return in main 


int menu();                                              // Start Menu for Write Time
int valid_time(int h, int m, int s);                     // Check Format Time

void Delay(int ms);                                      // Cross-Platform features: For delay output stream
void Clear();                                            // Cross-Platform features: For clear output stream
void start_timer();                                      // Start Timer Func
void show_time(my_Time* mt, int time_pass, char line[]); // Show now time


#endif //!TIMER_H_