#ifndef NEBULA_FLUX_DRV_IICXP_H
#define NEBULA_FLUX_DRV_IICXP_H

#include <driver/i2c.h>

#include "sys/kernel.h"

#define IIC_GPIO_SCL 8
#define IIC_GPIO_SDA 9
#define IIC_TIMEOUT_MS 1000
#define IIC_FREQUENCY_HZ (400 * 1000)
#define IIC_EXPANDER_ADDRESS 0b0100100
#define IIC_EXPANDER_MAX_IO 16

typedef struct
{
    i2c_config_t iic_config;
} iicxp_t;

nebula_err_t iicxp_init(iicxp_t** out_context);
nebula_err_t iicxp_read(iicxp_t* ctx, uint16_t* out_data);
nebula_err_t iicxp_write(iicxp_t* ctx, uint16_t in_data);
nebula_err_t iicxp_setpin(iicxp_t* ctx, uint8_t pin, bool state);
nebula_err_t iicxp_getpin(iicxp_t* ctx, uint8_t pin, bool* state);

#endif //NEBULA_FLUX_DRV_IICXP_H
