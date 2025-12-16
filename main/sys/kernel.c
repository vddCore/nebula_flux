#include <stdio.h>
#include <math.h>
#include <time.h>

#include <esp_task_wdt.h>

#include "drv/ws2812.h"
#include "drv/iicxp.h"
#include "sys/lp.h"
#include "sys/kernel.h"
#include "sys/task.h"

static void start_task_led(void)
{
    ws2812_t* ws2812 = NULL;
    if (ws2812_init(LP_LED_GPIO, LP_LED_COUNT, &ws2812) == NEBULA_OK)
    {
        ws2812_clear(ws2812, true);

        lp_t* lp = NULL;
        if (!lp_init(ws2812, &lp))
        {
            xTaskCreate(
                task_led,
                "led",
                2048,
                lp,
                NEBULA_TASK_PRIORITY_HIGH,
                NULL
            );
        }
    }
}

static void start_task_iicxp(void)
{
    iicxp_t* iicxp = NULL;
    if (iicxp_init(&iicxp) == NEBULA_OK)
    {
        xTaskCreate(
            task_iicxp,
            "iicxp",
            2048,
            iicxp,
            NEBULA_TASK_PRIORITY_MEDIUM,
            NULL
        );
    }
}

void app_main(void)
{
    srand(time(NULL));
    esp_task_wdt_deinit();

    start_task_led();
    start_task_iicxp();
}
