#include <drv/iicxp.h>
#include <sys/kernel.h>

nebula_err_t iic_init(iic_context_t** out_context)
{
    nebula_err_t result = NEBULA_OK;

    iic_context_t* ctx = calloc(1, sizeof(iic_context_t));
    if (!ctx)
    {
        result = NEBULA_ERR_OUT_OF_MEMORY;
        goto __ret;
    }

    i2c_config_t iic_config = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = IIC_GPIO_SDA,
        .scl_io_num = IIC_GPIO_SCL,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = IIC_FREQUENCY_HZ,
    };

    if (i2c_param_config(I2C_NUM_0, &iic_config) != ESP_OK)
    {
        result = NEBULA_ERR_IO;
        goto __err;
    }

    if (i2c_driver_install(I2C_NUM_0, I2C_MODE_MASTER, 0, 0, 0) != ESP_OK)
    {
        result = NEBULA_ERR_IO;
        goto __err;
    }

    ctx->iic_config = iic_config;
    *out_context = ctx;

__ret:
    return result;

__err:
    if (ctx != NULL)
    {
        free(ctx);
    }

    goto __ret;
}

nebula_err_t iic_xp_write(iic_context_t* ctx, const uint16_t in_data)
{
    nebula_err_t result = NEBULA_OK;

    if (!ctx)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __ret;
    }

    const esp_err_t i2c_result = i2c_master_write_to_device(
        I2C_NUM_0,
        IIC_EXPANDER_ADDRESS,
        (uint8_t*)&in_data,
        sizeof(uint16_t),
        IIC_TIMEOUT_MS / portTICK_PERIOD_MS
    );

    if (i2c_result != ESP_OK)
    {
        result = NEBULA_ERR_IO;
    }

__ret:
    return result;
}

nebula_err_t iic_xp_read(iic_context_t* ctx, uint16_t* out_data)
{
    nebula_err_t result = NEBULA_OK;

    if (!ctx || !out_data)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __ret;
    }

    const esp_err_t i2c_result = i2c_master_read_from_device(
        I2C_NUM_0,
        IIC_EXPANDER_ADDRESS,
        (uint8_t*)out_data,
        sizeof(uint16_t),
        IIC_TIMEOUT_MS / portTICK_PERIOD_MS
    );

    if (i2c_result != ESP_OK)
    {
        result = NEBULA_ERR_IO;
    }

__ret:
    return result;
}

nebula_err_t iic_xp_setpin(iic_context_t* ctx, const uint8_t pin, const bool state)
{
    nebula_err_t result = NEBULA_OK;

    if (!ctx)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __ret;
    }

    uint16_t data = 0;
    iic_xp_read(ctx, &data);

    if (state)
    {
        data |= (uint16_t)(1 << pin);
    }
    else
    {
        data &= ~(uint16_t)(1 << pin);
    }

    iic_xp_write(ctx, data);

__ret:
    return result;
}

nebula_err_t iic_xp_getpin(iic_context_t* ctx, const uint8_t pin, bool* state)
{
    nebula_err_t result = NEBULA_OK;

    if (!ctx)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __ret;
    }

    uint16_t data = 0;
    iic_xp_read(ctx, &data);

    *state = ((data & (1 << pin)) >> pin);

    __ret:
        return result;
}
