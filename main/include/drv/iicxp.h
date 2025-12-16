#ifndef FIRMWARE_NEBULA_STATPANEL_IIC_H
#define FIRMWARE_NEBULA_STATPANEL_IIC_H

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
} iic_context_t;

nebula_err_t iic_init(iic_context_t** out_context);
nebula_err_t iic_xp_read(iic_context_t* ctx, uint16_t* out_data);
nebula_err_t iic_xp_write(iic_context_t* ctx, uint16_t in_data);
nebula_err_t iic_xp_setpin(iic_context_t* ctx, uint8_t pin, bool state);
nebula_err_t iic_xp_getpin(iic_context_t* ctx, uint8_t pin, bool* state);

#endif //FIRMWARE_NEBULA_STATPANEL_IIC_H
