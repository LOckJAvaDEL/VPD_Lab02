#include <stdio.h>

int main(void) {
    int b = 3;
    int a = b++ + ++b; /* Deliberate undefined behavior: no correct numeric answer. */
    printf("UNDEFINED BEHAVIOR observation only: a=%d b=%d\n", a, b);
    return 0;
}
