#include <stdio.h>

int main(void) {
    int number = 0;
    unsigned int unsigned_number = 0;
    double real = 0.0;
    printf("304: dec=%d oct=%o hex=%X\n", 304, 304u, 304u);
    printf("local address=%p\n", (void *)&number);
    printf("AAA\tBBB\n");
    printf("first\rSECOND\n");
    const char with_zero[] = "one\0two\n";
    printf("%s", with_zero);
    puts(" <- string output stopped at NUL");
    printf("quote: \"C\" and slash: \\\n");
    printf("vertical:\vEND\n");
    printf("single quote: \' bell:\aEND\n");
    printf("Enter int, unsigned int, double (example: -10 20 3.5):\n");
    if (scanf("%d", &number) != 1) {
        fprintf(stderr, "Invalid integer input\n");
        return 1;
    }
    if (scanf("%u", &unsigned_number) != 1) {
        fprintf(stderr, "Invalid unsigned input\n");
        return 1;
    }
    /* scanf uses %lf for double, while printf uses %f. */
    if (scanf("%lf", &real) != 1) {
        fprintf(stderr, "Invalid double input\n");
        return 1;
    }
    printf("Read: int=%d unsigned=%u double=%.3f\n", number, unsigned_number, real);
    return 0;
}
