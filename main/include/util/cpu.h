#ifndef NEBULA_FLUX_UTIL_CPU_H
#define NEBULA_FLUX_UTIL_CPU_H

#include <esp_cpu.h>

#define CPU_IRQD(mstatus_var)              \
    do {                                   \
        uint32_t _tmp;                     \
        __asm__ volatile(                  \
            "csrrc %0, mstatus, 8"         \
            : "=r"(_tmp)                   \
            :: "memory"                    \
        );                                 \
        mstatus_var = _tmp;                \
    } while(0)

#define CPU_IRQE(mstatus_var)              \
    do {                                   \
        __asm__ volatile(                  \
            "csrw mstatus, %0"             \
            :: "r"(mstatus_var)            \
            : "memory"                     \
        );                                 \
    } while(0)

#define CPU_DELAY(cycles)                                                   \
    do {                                                                    \
        uint32_t _start = esp_cpu_get_cycle_count();                        \
        while ((uint32_t)(esp_cpu_get_cycle_count() - _start) < (cycles)) { \
            __asm__ volatile("nop");                                        \
    }                                                                       \
} while(0)

#endif //NEBULA_FLUX_UTIL_CPU_H
