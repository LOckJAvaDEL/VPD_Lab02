#include <stdio.h>

int main(void) {
    int a = 5;
    int b = 3;
    int result = a+++b; /* Tokens: a, ++, +, b. */
    printf("a+++b = %d; a=%d b=%d\n", result, a, b);
    a = 5;
    b = 8;
    result = b---a; /* Tokens: b, --, -, a. */
    printf("b---a = %d; a=%d b=%d\n", result, a, b);
    printf("2 + 3 * 4 = %d\n", 2 + 3 * 4);
    printf("(2 + 3) * 4 = %d\n", (2 + 3) * 4);
    printf("1 << (2 + 1) = %u\n", 1u << (2 + 1));
    printf("(1 << 2) + 1 = %u\n", (1u << 2) + 1);
    printf("3 < 5 = %d; 3 == 5 = %d\n", 3 < 5, 3 == 5);
    printf("6 & 3 = %u; 6 ^ 3 = %u\n", 6u & 3u, 6u ^ 3u);
    printf("(3 < 5) && (5 != 0) = %d\n", (3 < 5) && (5 != 0));
    printf("(3 == 5) || (5 != 0) = %d\n", (3 == 5) || (5 != 0));
    puts("a = b++ + ++b has unsequenced modifications: undefined behavior."); //уметь обьяснить эту проблему
    return 0;
}
