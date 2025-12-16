#ifndef FIRMWARE_NEBULA_STATPANEL_WS2812_H
#define FIRMWARE_NEBULA_STATPANEL_WS2812_H

#include <portmacro.h>

#include "sys/kernel.h"

/* Cycle count, assumes 160MHz */
#define WS2812_T0H  64     // 0.4 us
#define WS2812_T0L  136    // 0.85 us
#define WS2812_T1H  136    // 0.85 us
#define WS2812_T1L  64     // 0.4 us
#define WS2812_LATCH 9000  // >50 us

typedef struct
{
    uint16_t led_count;
    uint8_t gpio;
    uint8_t (*led_buffer)[3];
} ws2812_t;

nebula_err_t ws2812_init(uint8_t gpio, uint16_t led_count, ws2812_t** out_ws2812);
nebula_err_t ws2812_set_led(const ws2812_t* ws2812, uint16_t idx, uint8_t r, uint8_t g, uint8_t b);
void ws2812_render(const ws2812_t* ws2812);
void ws2812_clear(const ws2812_t* ws2812, bool immediate);

#endif //FIRMWARE_NEBULA_STATPANEL_WS2812_H