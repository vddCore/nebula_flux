#include <stdio.h>
#include <math.h>
#include <time.h>

#include <esp_log_buffer.h>

#include "drv/ws2812.h"
#include "drv/iicxp.h"
#include "sys/lp.h"
#include "sys/kernel.h"

typedef struct
{
    uint16_t led;
    uint8_t r;
    uint8_t g;
    uint8_t b;
} led_cmd_t;

static void led_task(void* arg)
{
    const lp_context_t* lp = (lp_context_t*)arg;
    double t = 0;

    lp_statbar_pixel(lp, 0, 0, 127, 0);
    for (uint8_t i = 0; i < lp->progbar->pixel_count; i++) {
        lp_progbar_pixel(lp, i, 255, 0, 255);
    }

    while (1)
    {
        // lp_statbar_pixel(lp, 1, simulate_hdd_activity(), 0, 0);

        for (uint8_t x = 0; x < lp->progbar->pixel_count; x++)
        {
            lp_progbar_opacity(lp, (lp->progbar->pixel_count - x - 1), 63 * cos(x + (t + 4.667) / 3));
        }

        lp_render(lp);
        t += 0.3;

        vTaskDelay(pdMS_TO_TICKS(32));
    }
}

void app_main(void)
{
    srand(time(NULL));

    ws2812_t* ws2812 = NULL;
    lp_context_t* lp = NULL;

    if (!ws2812_init(LP_LED_GPIO, LP_LED_COUNT, &ws2812))
    {
        ws2812_clear(ws2812, true);

        if (!lp_init(ws2812, &lp))
        {
            xTaskCreate(
                led_task,
                "led",
                2048,
                lp,
                5,
                NULL
            );
        }
    }
}
