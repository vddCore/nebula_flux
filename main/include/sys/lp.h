#ifndef FIRMWARE_NEBULA_STATPANEL_LED_PANEL_H
#define FIRMWARE_NEBULA_STATPANEL_LED_PANEL_H

#include "drv/ws2812.h"
#include "sys/kernel.h"

#define LP_LED_GPIO 21
#define LP_LED_COUNT 16
#define LP_ROW_LENGTH 8

#define LP_STATLED_0 0
#define LP_STATLED_1 1
#define LP_STATLED_2 2
#define LP_STATLED_3 3
#define LP_STATLED_4 4
#define LP_STATLED_5 5
#define LP_STATLED_6 6
#define LP_STATLED_7 7

#define LP_STATLED_POWER LP_STATLED_0
#define LP_STATLED_HDD LP_STATLED_1

typedef uint8_t* lp_opacity_buffer_t;
typedef uint8_t (*lp_color_buffer_t)[3];

typedef struct
{
    uint8_t pixel_count;
    lp_opacity_buffer_t opacity;
    lp_color_buffer_t color;
} bar_buffer_t;

typedef struct
{
    bar_buffer_t* progbar;
    bar_buffer_t* statbar;
    ws2812_t* ws2812;
} lp_context_t;

nebula_err_t lp_init(ws2812_t* ws2812, lp_context_t** out_context);
nebula_err_t lp_render(const lp_context_t* context);

nebula_err_t lp_progbar_pixel(
    const lp_context_t* context,
    uint8_t x,
    uint8_t r,
    uint8_t g,
    uint8_t b
);

nebula_err_t lp_progbar_opacity(
    const lp_context_t* context,
    uint8_t x,
    uint8_t a
);

nebula_err_t lp_statbar_pixel(
    const lp_context_t* context,
    uint8_t x,
    uint8_t r,
    uint8_t g,
    uint8_t b
);

nebula_err_t lp_statbar_opacity(
    const lp_context_t* context,
    uint8_t x,
    uint8_t a
);

#endif // FIRMWARE_NEBULA_STATPANEL_LED_PANEL_H