#include <limits.h>
#include <stdint.h> //всякая бурмалда тобиш макросы
#include <stdio.h>
#include "demos.h"

void types_demo(void) {
    /* sizeof returns a size in C bytes; %zu prints its size_t result. */
    printf("=== Type sizes (bytes) ===\n");
    printf("sizeof(char)               = %zu\n", sizeof(char));
    printf("sizeof(signed char)        = %zu\n", sizeof(signed char));
    printf("sizeof(unsigned char)      = %zu\n", sizeof(unsigned char));
    printf("sizeof(short)              = %zu\n", sizeof(short));
    printf("sizeof(unsigned short)     = %zu\n", sizeof(unsigned short));
    printf("sizeof(int)                = %zu\n", sizeof(int));
    printf("sizeof(unsigned int)       = %zu\n", sizeof(unsigned int));
    printf("sizeof(long)               = %zu\n", sizeof(long));
    printf("sizeof(unsigned long)      = %zu\n", sizeof(unsigned long));
    printf("sizeof(long long)          = %zu\n", sizeof(long long));
    printf("sizeof(unsigned long long) = %zu\n", sizeof(unsigned long long));
    printf("sizeof(float)              = %zu\n", sizeof(float));
    printf("sizeof(double)             = %zu\n", sizeof(double));
    printf("sizeof(long double)        = %zu\n", sizeof(long double));
    printf("sizeof(void *)             = %zu\n", sizeof(void *));
    printf("sizeof(uint8_t)            = %zu\n", sizeof(uint8_t));
    printf("sizeof(uint16_t)           = %zu\n", sizeof(uint16_t));
    printf("sizeof(uint32_t)           = %zu\n", sizeof(uint32_t));
    printf("sizeof(uint64_t)           = %zu\n", sizeof(uint64_t));
    printf("CHAR_BIT = %d bits per byte\n", CHAR_BIT);

    /* These limits come from the compiler's standard headers. */
    printf("\n=== Integer limits ===\n");
    printf("INT_MIN = %d\n", INT_MIN);
    printf("INT_MAX = %d\n", INT_MAX);
    printf("UINT_MAX = %u\n", UINT_MAX);
    printf("UINT8_MAX = %u\n", (unsigned int)UINT8_MAX);
    printf("UINT32_MAX = %llu\n", (unsigned long long)UINT32_MAX);
    printf("UINT64_MAX = %llu\n", (unsigned long long)UINT64_MAX);

    /* Different source spellings can describe the same integer value. */
    int decimal = 304;
    int octal = 0460;
    int hexadecimal = 0x130;
    printf("\n=== One value, different bases ===\n");
    printf("dec=%d oct=%o hex=%X\n", decimal, (unsigned int)decimal,
           (unsigned int)decimal);
    printf("304 == 0460: %d\n", decimal == octal);
    printf("304 == 0x130: %d\n", decimal == hexadecimal);

    /* Every next power is twice the previous one. No floating-point pow. */
    printf("\n=== Powers of two ===\n");
    uint64_t power = 1;
    for (unsigned int exponent = 0; exponent <= 20; ++exponent) {
        printf("2^%2u = %llu\n", exponent, (unsigned long long)power);
        power *= 2;
    }
    printf("2^32 = %llu\n", (unsigned long long)(UINT64_C(1) << 32));
    printf("2^48 = %llu\n", (unsigned long long)(UINT64_C(1) << 48));
    printf("2^64 = 18446744073709551616 (decimal notation; not a uint64_t value)\n");
    printf("uint64_t stops at 2^64 - 1 = %llu\n",
           (unsigned long long)UINT64_MAX);

    printf("\n=== Storage units on this machine ===\n");
    printf("1 byte = %d bits\n", CHAR_BIT);
    printf("1 KiB = 1024 bytes\n");
    printf("1 MiB = 1024 KiB = %llu bytes\n", 1024ULL * 1024ULL);
    printf("1 GiB = 1024 MiB = %llu bytes\n", 1024ULL * 1024ULL * 1024ULL);
    printf("Decimal units: 1 kB = 1000 bytes, 1 MB = 1000000 bytes\n");
}

#ifndef LAB2_NO_STANDALONE
int main(void) {
    types_demo();
    return 0;
}
#endif
