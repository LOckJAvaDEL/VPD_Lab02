#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "device.h"
#include "demos.h"
#include "timer.h"
#include "workload_config.h"

enum LabStage { STAGE_FOR, STAGE_WHILE, STAGE_DO_WHILE, STAGE_DONE };
enum LabFlag {
    FLAG_TYPES = 1u << 0, FLAG_ARRAYS = 1u << 1, FLAG_BITS = 1u << 2,
    FLAG_FOR = 1u << 3, FLAG_WHILE = 1u << 4, FLAG_DO = 1u << 5
};

static void print_progress(const char *stage, uint64_t done, uint64_t total) {
    unsigned percent = (unsigned)(done * 100 / total);
    unsigned filled = percent * 30 / 100;
    printf("\r%-12s [", stage);
    for (unsigned i = 0; i < 30; ++i) { putchar(i < filled ? '#' : '-'); }
    printf("] %3u%% (%" PRIu64 "/%" PRIu64 ")", percent, done, total);
    fflush(stdout);
}

static void update_progress(const char *stage, uint64_t done, uint64_t total,
                            uint64_t step) {
    if (done % step == 0 || done == total) { print_progress(stage, done, total); }
}

int main(int argc, char *argv[]) {
    uint64_t iterations = DEFAULT_ITERATIONS;
    if (argc == 3 && strcmp(argv[1], "--iterations") == 0) {
        char *end = NULL;
        errno = 0;
        unsigned long long parsed = strtoull(argv[2], &end, 10);
        if (errno || argv[2][0] == '-' || end == argv[2] || *end != '\0' ||
            parsed < 100000 || parsed > 1000000000ULL) {
            fprintf(stderr, "Iterations must be an integer from 100000 to 1000000000\n");
            return 1;
        }
        iterations = (uint64_t)parsed;
    } else if (argc != 1) {
        fprintf(stderr, "Usage: %s [--iterations COUNT]\n", argv[0]);
        return 1;
    }
    unsigned completed = 0;
    puts("VPD Lab02 | Korzhov Daniil Kirillovich | group 103 | number 10");
    types_demo();
    completed |= FLAG_TYPES;
    arrays_demo();
    completed |= FLAG_ARRAYS;
    bits_demo();
    completed |= FLAG_BITS;
    auto int local_value = 304;
    register int historical_hint = 10;
    printf("auto int=%d register int=%d\n", local_value, historical_hint);

    enum LabStage stage = STAGE_FOR;
    uint64_t checksums[3] = {0};
    uint64_t step = iterations / 100;
    printf("\nWorkload: %" PRIu64 " values per stage; no sleep\n", iterations);
    LabTimer timer;
    timer_start(&timer);
    while (stage != STAGE_DONE) {
        uint64_t state = UINT64_C(3040);
        uint64_t i = 0;
        switch (stage) {
            case STAGE_FOR:
                print_progress("for", 0, iterations);
                for (i = 0; i < iterations; ++i) {
                    state = device_process(state, i);
                    update_progress("for", i + 1, iterations, step);
                }
                checksums[0] = state;
                completed |= FLAG_FOR;
                stage = STAGE_WHILE;
                break;
            case STAGE_WHILE:
                print_progress("while", 0, iterations);
                while (i < iterations) {
                    state = device_process(state, i);
                    ++i;
                    update_progress("while", i, iterations, step);
                }
                checksums[1] = state;
                completed |= FLAG_WHILE;
                stage = STAGE_DO_WHILE;
                break;
            case STAGE_DO_WHILE:
                print_progress("do-while", 0, iterations);
                do {
                    state = device_process(state, i);
                    ++i;
                    update_progress("do-while", i, iterations, step);
                } while (i < iterations);
                checksums[2] = state;
                completed |= FLAG_DO;
                stage = STAGE_DONE;
                break;
            case STAGE_DONE:
                break;
        }
        device_tick();
        putchar('\n');
    }
    LabElapsed elapsed = timer_stop(&timer);
    printf("checksum for=%" PRIu64 " while=%" PRIu64 " do=%" PRIu64 "\n",
           checksums[0], checksums[1], checksums[2]);
    if (checksums[0] != checksums[1] || checksums[0] != checksums[2]) { return 2; }
    printf("time/difftime: %.0f s\nclock/CLOCKS_PER_SEC: %.6f s\nhigh-resolution: %.6f s\n",
           elapsed.wall_seconds, elapsed.clock_seconds, elapsed.highres_seconds);
    printf("CLOCKS_PER_SEC=%ld (conversion factor, not CPU frequency)\n", (long)CLOCKS_PER_SEC);
    printf("global_runs=%lu internal=%lu local_static_calls=%lu\n", global_runs,
           device_internal_calls(), device_local_calls());
    const unsigned required = FLAG_TYPES | FLAG_ARRAYS | FLAG_BITS | FLAG_FOR | FLAG_WHILE | FLAG_DO;
    printf("completed=0x%02X binary=", completed);
    print_binary8((uint8_t)completed);
    printf(" all_required=%s\n", (completed & required) == required ? "YES" : "NO");
    return (completed & required) == required ? 0 : 3;
}
