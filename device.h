#ifndef DEVICE_H
#define DEVICE_H

#include <stdint.h>

enum RegisterBit {
    REG_POWER = 1u << 0,
    REG_READY = 1u << 1,
    REG_ERROR = 1u << 2,
    REG_TX = 1u << 3,
    REG_RX = 1u << 4
};

extern unsigned long global_runs; //Сообщаем, что существует глобальная переменная global_runs, определённая в другом месте. Здесь новую отдельную переменную не создаём.
void device_tick(void);
unsigned long device_internal_calls(void);
unsigned long device_local_calls(void);
uint64_t device_process(uint64_t state, uint64_t index);
void print_binary8(uint8_t value);

#endif
