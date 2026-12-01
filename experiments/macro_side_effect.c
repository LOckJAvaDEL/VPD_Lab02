#include <stdio.h>
#define GOOD_SQUARE(x) ((x) * (x))

int main(void) {
    int i = 3;
    int result = GOOD_SQUARE(i++); /* Still UB despite the parentheses. */
    printf("UNDEFINED BEHAVIOR observation only: result=%d i=%d\n", result, i);
    return 0;
}
