#include <stdio.h>
#include "demos.h"

static void print_arrays(const char *chars, const int *integers, const double *reals) {
    puts("char codes (10 per row):");
    for (size_t i = 0; i < 304; ++i) {
        printf("%3u%c", (unsigned int)(unsigned char)chars[i],
               (i + 1) % 10 == 0 || i == 303 ? '\n' : ' ');
    }
    puts("integers:");
    for (size_t i = 0; i < 25; ++i) {
        printf("[%2zu] %d\n", i, integers[i]);
    }
    puts("reals:");
    for (size_t i = 0; i < 25; ++i) {
        printf("[%2zu] %.2f\n", i, reals[i]); //печать с двумя знаками после запятой
    }
}

void arrays_demo(void) {
    char chars[304] = {0};
    int integers[25] = {0};
    double reals[25] = {0};
    puts("\n=== Initialized arrays ===");
    printf("char: total=%zu element=%zu count=%zu\n", sizeof(chars),
           sizeof(chars[0]), sizeof(chars) / sizeof(chars[0]));
    printf("int: total=%zu element=%zu count=%zu\n", sizeof(integers),
           sizeof(integers[0]), sizeof(integers) / sizeof(integers[0])); //26-31 инициаизация переменных
    printf("double: total=%zu element=%zu count=%zu\n", sizeof(reals),
           sizeof(reals[0]), sizeof(reals) / sizeof(reals[0]));
    puts("After explicit zero initialization:");
    print_arrays(chars, integers, reals);
    for (size_t i = 0; i < sizeof(chars) / sizeof(chars[0]); ++i) {
        chars[i] = (char)('A' + i % 26);
    }
    for (size_t i = 0; i < 25; ++i) {
        integers[i] = (int)(i + 1) * 10;
        reals[i] = (double)(i + 1) / 2.0;
    }
    puts("After filling with letters, tens and halves:"); //сообщаем программе что массивы заполнены
    print_arrays(chars, integers, reals);
    puts("char values (10 per row):");
    for (size_t i = 0; i < 304; ++i) {
        printf("%c%c", chars[i], (i + 1) % 10 == 0 || i == 303 ? '\n' : ' ');
    }
}

#ifndef LAB2_NO_STANDALONE //	Следующие строки включаются при компиляции, только если макрос LAB2_NO_STANDALONE не определён.
int main(void) {
    arrays_demo();
    return 0;
}
#endif
