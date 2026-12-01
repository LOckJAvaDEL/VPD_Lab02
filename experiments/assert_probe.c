#include <stdio.h>
_Static_assert(sizeof(char) == 1, "C byte has size one");
int main(void) {
    puts("static assertion accepted");
    return 0;
}
