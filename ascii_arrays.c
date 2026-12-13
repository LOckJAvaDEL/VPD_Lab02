#include <stdio.h>

int main(void) {
    char a[] = {'M', 'A', 'I', '3', '0', '4', '\0'};
    short b[] = {'M', 'A', 'I', '3', '0', '4', '\0'};
    int c[] = {'M', 'A', 'I', '3', '0', '4', '\0'};
    unsigned long long d[] = {'M', 'A', 'I', '3', '0', '4', '\0'};
    for (size_t i = 0; i < 6; ++i) { printf("%c", a[i]); } //%c это спецификатор для раоты с одним символом
    putchar('\n');
    for (size_t i = 0; i < 6; ++i) { printf("%c", (int)b[i]); } //int приводит для работой с %с
    putchar('\n');
    for (size_t i = 0; i < 6; ++i) { printf("%c", c[i]); }
    putchar('\n');
    for (size_t i = 0; i < 6; ++i) { printf("%c", (int)d[i]); }
    putchar('\n');
    printf("with terminator: char=%zu short=%zu int=%zu ull=%zu\n", //печать всех четырех размеров массивов целиком
           sizeof(a), sizeof(b), sizeof(c), sizeof(d));
    printf("six data elements only: char=%zu short=%zu int=%zu ull=%zu\n", //Печатаем размер только шести полезных элементов
           6 * sizeof(a[0]), 6 * sizeof(b[0]), 6 * sizeof(c[0]), 6 * sizeof(d[0]));
    printf("char array as %%s: %s\n", a);
    puts("Other element types are not C strings; see separate unsafe experiment.");
    /* A pointer to the entire array differs from a pointer to its first element. */
    int (*whole)[7] = &c; //разница между указателем на массив и указателем на первый элемент массива
    int *first = c;
    printf("first=%p whole=%p; next-element=%p next-array=%p\n",
           (void *)first, (void *)whole, (void *)(first + 1), (void *)(whole + 1));
    const unsigned char *bytes = (const unsigned char *)c; //рассматриваем адрес начала массива как указатель на его байты.
    printf("object bytes of first int:");
    for (size_t i = 0; i < sizeof(c[0]); ++i) { printf(" %02X", (unsigned int)bytes[i]); }
    putchar('\n');
    return 0;
}
