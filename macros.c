#include <stdio.h>
#include <stddef.h>

#define BUFFER_SIZE 304
#define BAD_SQUARE(x) x * x
#define GOOD_SQUARE(x) ((x) * (x))
#define STRINGIFY(x) #x
#define CONCAT(a, b) a##b
#ifdef DEBUG
#define DEBUG_LOG(msg) fprintf(stderr, "DEBUG: %s\n", msg)
#else
#define DEBUG_LOG(msg) ((void)0)
#endif

static int square(int x) { return x * x; }

int main(void) {
    const size_t buffer_size = 304;
    int CONCAT(student_, number) = 10;
    printf("macro=%d const object=%zu\n", BUFFER_SIZE, buffer_size);
    printf("BAD_SQUARE(2 + 3)=%d\n", BAD_SQUARE(2 + 3));
    printf("GOOD_SQUARE(2 + 3)=%d\n", GOOD_SQUARE(2 + 3));
    printf("STRINGIFY: %s\n", STRINGIFY(304 * 10));
    printf("CONCAT produced student_number=%d\n", student_number);
    int i = 3;
    int result = square(i++);
    printf("function square(i++): result=%d i=%d\n", result, i);
    puts("GOOD_SQUARE(i++) expands to two unsequenced increments: UB; isolated separately.");
    DEBUG_LOG("conditional compilation is enabled");
    return 0;
}
