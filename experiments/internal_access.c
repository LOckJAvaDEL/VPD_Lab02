#include "../device.h"

/* This declaration cannot expose device.c's internal-linkage object. */
extern unsigned long internal;
int main(void) {
    return (int)internal;
}
