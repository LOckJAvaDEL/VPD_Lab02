/* Intentionally invalid experiment. Never included in the normal project. */
#include <stdio.h>

int main(void) {
    char chars[304];
    int integers[25];
    double reals[25];
    puts("UNINITIALIZED READ: observations have no guaranteed meaning; possible UB.");
    for (size_t i = 0; i < 304; ++i) {
        printf("%3d%c", (int)chars[i], (i + 1) % 10 == 0 || i == 303 ? '\n' : ' ');
    }
    for (size_t i = 0; i < 25; ++i) { printf("int[%zu]=%d\n", i, integers[i]); }
    for (size_t i = 0; i < 25; ++i) { printf("double[%zu]=%g\n", i, reals[i]); }
    return 0;
}
