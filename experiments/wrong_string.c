/* argv selects one independent invalid printf experiment. */
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    short b[] = {'M', 'A', 'I', '3', '0', '4', '\0'};
    int c[] = {'M', 'A', 'I', '3', '0', '4', '\0'};
    unsigned long long d[] = {'M', 'A', 'I', '3', '0', '4', '\0'};
    if (argc != 2) { return 1; }
    puts("WRONG %s ARGUMENT TYPE: undefined behavior; not a valid C string.");
    switch (atoi(argv[1])) {
        case 0: printf("%s\n", b); break;
        case 1: printf("%s\n", c); break;
        case 2: printf("%s\n", d); break;
        default: return 1;
    }
    return 0;
}
