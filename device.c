#include <stdio.h>
#include "device.h"
#include "demos.h"

unsigned long global_runs = 0;
static unsigned long internal = 0; /* Internal linkage: only this source file. */

/* Returning calls makes the persistent local state observable. */
static unsigned long count_call(int increment) {
    static unsigned long calls = 0;
    if (increment) { ++calls; }
    return calls;
}

void device_tick(void) {
    ++global_runs;
    ++internal;
    (void)count_call(1);
}

unsigned long device_internal_calls(void) { return internal; }
unsigned long device_local_calls(void) { return count_call(0); }

uint64_t device_process(uint64_t state, uint64_t index) {
    /* Unsigned arithmetic wraps modulo 2^64. Variable division is real work. */
    for (unsigned round = 0; round < 8; ++round) {
        state ^= (state << 13) ^ (state >> 7) ^ index;
        state = state * UINT64_C(6364136223846793005) + UINT64_C(1442695040888963407);
        state ^= state / ((state & UINT64_C(65535)) + 1);
    }
    return state;
}

void print_binary8(uint8_t value) {
    for (int bit = 7; bit >= 0; --bit) {
        putchar((value & (1u << bit)) ? '1' : '0');
    }
}

static void show_register(const char *action, uint8_t reg) {
    printf("%-18s dec=%3u hex=0x%02X bin=", action, (unsigned)reg, (unsigned)reg);
    print_binary8(reg);
    putchar('\n');
}

void bits_demo(void) {
    uint8_t reg = 0;
    puts("\n=== Device register ===");
    show_register("initial", reg);
    reg |= REG_POWER | REG_READY;
    show_register("set POWER READY", reg);
    reg |= REG_ERROR;
    show_register("set ERROR", reg);
    reg &= (uint8_t)~REG_ERROR;
    show_register("clear ERROR", reg);
    reg ^= REG_TX;
    show_register("toggle TX", reg);
    reg ^= REG_TX;
    show_register("toggle TX again", reg);
    unsigned n = 4;
    reg |= (uint8_t)(1u << n);
    show_register("set bit 4", reg);
    printf("POWER=%d ERROR=%d RX=%d\n", (reg & REG_POWER) != 0,
           (reg & REG_ERROR) != 0, (reg & REG_RX) != 0);
}
