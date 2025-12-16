#include <string.h>

#include <soc/gpio_struct.h>
#include <driver/gpio.h>

#include "drv/ws2812.h"
#include "util/cpu.h"

static void ws2812_bit(const ws2812_t* ws2812, const uint8_t bit) {
    if (bit) {
        GPIO.out_w1ts.val = (1U << ws2812->gpio);
        CPU_DELAY(WS2812_T1H);
        GPIO.out_w1tc.val = (1U << ws2812->gpio);
        CPU_DELAY(WS2812_T1L);
    } else {
        GPIO.out_w1ts.val = (1U << ws2812->gpio);
        CPU_DELAY(WS2812_T0H);
        GPIO.out_w1tc.val = (1U << ws2812->gpio);
        CPU_DELAY(WS2812_T0L);
    }
}

static void ws2812_latch(const ws2812_t* ws2812)
{
    GPIO.out_w1tc.val = (1U << ws2812->gpio);
    CPU_DELAY(WS2812_LATCH);
}

static void ws2812_byte(const ws2812_t* ws2812, const uint8_t val)
{
    for (int i = 7; i >= 0; i--) {
        ws2812_bit(ws2812, (val >> i) & 1);
    }
}

static void ws2812_colorseq(const ws2812_t* ws2812, const uint16_t idx)
{
    ws2812_byte(ws2812, ws2812->led_buffer[idx][0]);
    ws2812_byte(ws2812, ws2812->led_buffer[idx][1]);
    ws2812_byte(ws2812, ws2812->led_buffer[idx][2]);
}

nebula_err_t ws2812_init(const uint8_t gpio, const uint16_t led_count, ws2812_t** out_ws2812)
{
    nebula_err_t result = NEBULA_OK;
    ws2812_t* ws2812 = NULL;

    if (!out_ws2812)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __err;
    }

    ws2812 = (ws2812_t*)calloc(1, sizeof(ws2812_t));
    if (!ws2812)
    {
        result = NEBULA_ERR_OUT_OF_MEMORY;
        goto __err;
    }

    ws2812->led_count = led_count;
    ws2812->gpio = gpio;
    ws2812->led_buffer = calloc(
        ws2812->led_count,
        sizeof *ws2812->led_buffer
    );

    if (!ws2812->led_buffer)
    {
        result = NEBULA_ERR_OUT_OF_MEMORY;
        goto __err;
    }

    *out_ws2812 = ws2812;

    const gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << ws2812->gpio),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&io_conf);

__ret:
    return result;

__err:
    if (ws2812)
    {
        if (ws2812->led_buffer)
        {
            free(ws2812->led_buffer);
        }

        free(ws2812);
    }

    goto __ret;
}

nebula_err_t ws2812_set_led(
    const ws2812_t* ws2812,
    const uint16_t idx,
    const uint8_t r,
    const uint8_t g,
    const uint8_t b)
{
    if (!ws2812)
    {
        return NEBULA_ERR_INVALID_PARAMETER;
    }

    if (idx >= ws2812->led_count)
    {
        return NEBULA_ERR_INVALID_PARAMETER;
    }

    ws2812->led_buffer[idx][0] = g;
    ws2812->led_buffer[idx][1] = r;
    ws2812->led_buffer[idx][2] = b;

    return NEBULA_OK;
}

void ws2812_render(const ws2812_t* ws2812)
{
    if (!ws2812) return;

    portDISABLE_INTERRUPTS();

    for (uint16_t i = 0; i < ws2812->led_count; i++) {
        ws2812_colorseq(ws2812, i);
    }

    ws2812_latch(ws2812);

    portENABLE_INTERRUPTS();
}

void ws2812_clear(const ws2812_t* ws2812, const bool immediate)
{
    if (!ws2812) return;

    memset(
        ws2812->led_buffer,
        0,
        ws2812->led_count * sizeof *ws2812->led_buffer
    );

    if (immediate)
    {
        ws2812_render(ws2812);
    }
}