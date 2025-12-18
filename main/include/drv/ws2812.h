#ifndef NEBULA_FLUX_DRV_WS2812_H
#define NEBULA_FLUX_DRV_WS2812_H

#include "sys/kernel.h"

#define WS2812_T0H_TICKS  3
#define WS2812_T0L_TICKS  7
#define WS2812_T1H_TICKS  6
#define WS2812_T1L_TICKS  4
#define WS2812_LATCH_TICKS 350

typedef struct ws2812_system ws2812_system_t;

typedef struct
{
    uint16_t led_count;
    uint8_t gpio;

    ws2812_system_t* sys;
} ws2812_t;

nebula_err_t ws2812_init(ws2812_t* ws2812);
nebula_err_t ws2812_set_led(ws2812_t* ws2812, uint16_t idx, uint8_t r, uint8_t g, uint8_t b);
void ws2812_render(ws2812_t* ws2812);
void ws2812_clear(ws2812_t* ws2812, bool immediate);

#endif //NEBULA_FLUX_DRV_WS2812_H