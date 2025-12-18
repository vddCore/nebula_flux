#ifndef NEBULA_FLUX_HW_LP_H
#define NEBULA_FLUX_HW_LP_H

#include "drv/ws2812.h"
#include "sys/kernel.h"

#define LP_LED_GPIO 0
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
#define LP_STATLED_FRONT_GPIO_STROBE LP_STATLED_2

typedef uint8_t* lp_opacity_buffer_t;
typedef uint8_t (*lp_color_buffer_t)[3];

typedef enum
{
    LP_CMD_COLOR,
    LP_CMD_OPACITY
} lp_cmd_type_t;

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
} lp_t;

typedef struct
{
    lp_cmd_type_t type;
    uint8_t led_index;

    union
    {
        struct
        {
            uint8_t r;
            uint8_t g;
            uint8_t b;
        };

        struct
        {
            uint8_t a;
        };
    };
} lp_cmd_t;

nebula_err_t lp_init(ws2812_t* ws2812, lp_t** out_lp);
nebula_err_t lp_render(lp_t* context);
nebula_err_t lp_progbar_pixel(lp_t* context, uint8_t x, uint8_t r, uint8_t g, uint8_t b);
nebula_err_t lp_progbar_opacity(lp_t* context, uint8_t x, uint8_t a);
nebula_err_t lp_statbar_pixel(lp_t* context, uint8_t x, uint8_t r, uint8_t g, uint8_t b);
nebula_err_t lp_statbar_opacity(lp_t* context, uint8_t x, uint8_t a);

#endif //NEBULA_FLUX_HW_LP_H