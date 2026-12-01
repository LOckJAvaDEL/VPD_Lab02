/* Timer investigation only; Sleep is never used in the measured workload. */
#include <stdio.h>
#include <time.h>
#include <windows.h>

int main(void) {
    FILETIME creation, exit_time, kernel0, user0, kernel1, user1;
    ULARGE_INTEGER before, after;
    GetProcessTimes(GetCurrentProcess(), &creation, &exit_time, &kernel0, &user0);
    before.LowPart = user0.dwLowDateTime;
    before.HighPart = user0.dwHighDateTime;
    clock_t start = clock();
    Sleep(400);
    clock_t end = clock();
    GetProcessTimes(GetCurrentProcess(), &creation, &exit_time, &kernel1, &user1);
    after.LowPart = user1.dwLowDateTime;
    after.HighPart = user1.dwHighDateTime;
    printf("during 400ms idle: clock=%.6f user_CPU=%.6f CLOCKS_PER_SEC=%ld\n",
           (double)(end - start) / CLOCKS_PER_SEC,
           (double)(after.QuadPart - before.QuadPart) / 10000000.0,
           (long)CLOCKS_PER_SEC);
    return 0;
}
