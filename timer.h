#ifndef TIMER_H
#define TIMER_H

#include <time.h>

typedef struct {
    time_t wall;
    clock_t ticks;
    double highres;
} LabTimer;

typedef struct {
    double wall_seconds;
    double clock_seconds;
    double highres_seconds;
} LabElapsed;

double highres_seconds(void);
void timer_start(LabTimer *timer);
LabElapsed timer_stop(const LabTimer *timer);

#endif
