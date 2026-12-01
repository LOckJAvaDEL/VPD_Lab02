#include "timer.h"
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/time.h>
#endif

double highres_seconds(void) {
#ifdef _WIN32
    LARGE_INTEGER counter;
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / (double)frequency.QuadPart;
#else
    struct timeval now;
    gettimeofday(&now, NULL);
    return (double)now.tv_sec + (double)now.tv_usec / 1000000.0;
#endif
}

void timer_start(LabTimer *timer) {
    timer->wall = time(NULL);
    timer->ticks = clock();
    timer->highres = highres_seconds();
}

LabElapsed timer_stop(const LabTimer *timer) {
    LabElapsed elapsed;
    double high_end = highres_seconds();
    clock_t ticks_end = clock();
    time_t wall_end = time(NULL);
    elapsed.wall_seconds = difftime(wall_end, timer->wall);
    elapsed.clock_seconds = (double)(ticks_end - timer->ticks) / CLOCKS_PER_SEC;
    elapsed.highres_seconds = high_end - timer->highres;
    return elapsed;
}
