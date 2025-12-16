#ifndef FIRMWARE_NEBULA_STATPANEL_KERNEL_H
#define FIRMWARE_NEBULA_STATPANEL_KERNEL_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef enum NEBULA_ERROR
{
    NEBULA_OK = 0,
    NEBULA_ERR_IO = -1,
    NEBULA_ERR_OUT_OF_MEMORY = -2,
    NEBULA_ERR_INVALID_PARAMETER = -3
} nebula_err_t;

#endif // FIRMWARE_NEBULA_STATPANEL_KERNEL_H
