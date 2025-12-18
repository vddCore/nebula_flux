#ifndef NEBULA_FLUX_SYS_KERNEL_H
#define NEBULA_FLUX_SYS_KERNEL_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define NEBULA_TASK_PRIORITY_HIGH 8
#define NEBULA_TASK_PRIORITY_MEDIUM 5
#define NEBULA_TASK_PRIORITY_LOW 3

typedef enum NEBULA_ERROR
{
    NEBULA_OK = 0,
    NEBULA_ERR_IO = -1,
    NEBULA_ERR_OUT_OF_MEMORY = -2,
    NEBULA_ERR_INVALID_PARAMETER = -3,
    NEBULA_ERR_INVALID_DEVICE = -4
} nebula_err_t;

#endif //NEBULA_FLUX_SYS_KERNEL_H
