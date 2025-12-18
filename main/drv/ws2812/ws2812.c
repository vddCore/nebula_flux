#include <string.h>

#include <driver/rmt_tx.h>
#include <driver/rmt_types.h>

#include "drv/ws2812.h"

#define RMT_BUS_RESOLUTION_HZ 8 * 1000 * 1000

typedef struct ws2812_system
{
    rmt_channel_handle_t rmt_channel;
    rmt_tx_channel_config_t rmt_tx_cfg;

    rmt_copy_encoder_config_t rmt_encoder_cfg;
    rmt_encoder_handle_t rmt_encoder;

    rmt_transmit_config_t rmt_transmit_cfg;

    rmt_symbol_word_t* rmt_buffer;
    size_t rmt_buffer_len;

    uint8_t (*led_buffer)[3];
} ws2812_system_t;

static nebula_err_t _ws2812_bus_init(ws2812_t* ws2812)
{
    nebula_err_t result = NEBULA_OK;

    if (!ws2812)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __err;
    }

    ws2812_system_t* sys = ws2812->sys;
    if (!sys)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __err;
    }

    sys->rmt_buffer_len = (ws2812->led_count * 24) + 1;
    sys->rmt_buffer = calloc(1, sizeof(rmt_symbol_word_t) * sys->rmt_buffer_len);
    if (!sys->rmt_buffer)
    {
        result = NEBULA_ERR_OUT_OF_MEMORY;
        goto __err;
    }

    sys->rmt_tx_cfg.clk_src = RMT_CLK_SRC_DEFAULT;
    sys->rmt_tx_cfg.resolution_hz = RMT_BUS_RESOLUTION_HZ;
    sys->rmt_tx_cfg.gpio_num = ws2812->gpio;
    sys->rmt_tx_cfg.mem_block_symbols = 64;
    sys->rmt_tx_cfg.trans_queue_depth = 4;

    if (rmt_new_tx_channel(&sys->rmt_tx_cfg, &sys->rmt_channel) != ESP_OK)
    {
        result = NEBULA_ERR_IO;
        goto __err;
    }

    if (rmt_enable(sys->rmt_channel) != ESP_OK)
    {
        result = NEBULA_ERR_IO;
        goto __err;
    }

    if (rmt_new_copy_encoder(&sys->rmt_encoder_cfg, &sys->rmt_encoder))
    {
        result = NEBULA_ERR_IO;
        goto __err;
    }

    rmt_symbol_word_t *latch = &ws2812->sys->rmt_buffer[ws2812->sys->rmt_buffer_len - 1];
    latch->level0 = 0;
    latch->duration0 = WS2812_LATCH_TICKS;
    latch->level1 = 0;
    latch->duration1 = 0;

    sys->rmt_transmit_cfg.loop_count = 0;

__ret:
    return result;

__err:
    if (ws2812 && ws2812->sys)
    {
        if (ws2812->sys->rmt_buffer)
        {
            free(ws2812->sys->rmt_buffer);
        }
    }
    goto __ret;
}

static void _ws2812_bus_encode(uint8_t val, rmt_symbol_word_t* buf, size_t* index)
{
    for (int8_t i = 7; i >= 0; i--)
    {
        if (val & (1 << i))
        {
            buf[*index].level0 = 1;
            buf[*index].duration0 = WS2812_T1H_TICKS;
            buf[*index].level1 = 0;
            buf[*index].duration1 = WS2812_T1L_TICKS;
        }
        else
        {
            buf[*index].level0 = 1;
            buf[*index].duration0 = WS2812_T0H_TICKS;
            buf[*index].level1 = 0;
            buf[*index].duration1 = WS2812_T0L_TICKS;
        }

        (*index)++;
    }
}

nebula_err_t ws2812_init(ws2812_t* ws2812)
{
    nebula_err_t result = NEBULA_OK;
    ws2812_system_t* sys = NULL;

    if (!ws2812)
    {
        result = NEBULA_ERR_INVALID_DEVICE;
        goto __err;
    }

    if (ws2812->led_count <= 0)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __err;
    }

    sys = calloc(1, sizeof(*sys));
    if (!sys)
    {
        result = NEBULA_ERR_OUT_OF_MEMORY;
        goto __err;
    }

    sys->led_buffer = calloc(
        ws2812->led_count,
        sizeof(*sys->led_buffer)
    );

    if (!sys->led_buffer)
    {
        result = NEBULA_ERR_OUT_OF_MEMORY;
        goto __err;
    }

    ws2812->sys = sys;

    if (_ws2812_bus_init(ws2812) != NEBULA_OK)
    {
        result = NEBULA_ERR_IO;
        goto __err;
    }

__ret:
    return result;

__err:
    if (sys)
    {
        if (sys->led_buffer)
        {
            free(sys->led_buffer);
        }

        free(sys);
    }

    goto __ret;
}

nebula_err_t ws2812_set_led(ws2812_t* ws2812, uint16_t idx, uint8_t r, uint8_t g, uint8_t b)
{
    if (!ws2812)
    {
        return NEBULA_ERR_INVALID_PARAMETER;
    }

    if (idx >= ws2812->led_count)
    {
        return NEBULA_ERR_INVALID_PARAMETER;
    }

    ws2812->sys->led_buffer[idx][0] = g;
    ws2812->sys->led_buffer[idx][1] = r;
    ws2812->sys->led_buffer[idx][2] = b;

    return NEBULA_OK;
}

void ws2812_render(ws2812_t* ws2812)
{
    if (!ws2812) return;

    size_t index = 0;
    for (size_t i = 0; i < ws2812->led_count; i++)
    {
        _ws2812_bus_encode(ws2812->sys->led_buffer[i][0], ws2812->sys->rmt_buffer, &index);
        _ws2812_bus_encode(ws2812->sys->led_buffer[i][1], ws2812->sys->rmt_buffer, &index);
        _ws2812_bus_encode(ws2812->sys->led_buffer[i][2], ws2812->sys->rmt_buffer, &index);
    }

    rmt_transmit(
        ws2812->sys->rmt_channel,
        ws2812->sys->rmt_encoder,
        ws2812->sys->rmt_buffer,
        ws2812->sys->rmt_buffer_len * sizeof(rmt_symbol_word_t),
        &ws2812->sys->rmt_transmit_cfg
    );
}

void ws2812_clear(ws2812_t* ws2812, bool immediate)
{
    if (!ws2812) return;

    memset(
        ws2812->sys->led_buffer,
        0,
        ws2812->led_count * sizeof(*ws2812->sys->led_buffer)
    );

    if (immediate)
    {
        ws2812_render(ws2812);
    }
}