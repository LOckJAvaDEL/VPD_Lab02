#include <stdio.h>

int main(void) {
    const int values[] = {10, 103, 304, 3040};
    const size_t count = sizeof(values) / sizeof(values[0]);
    for (size_t i = 0; i < count; ++i) {
        printf("%d\n", values[i]);
    }
    return 0;
}
