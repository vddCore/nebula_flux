#include <stdio.h>
#include <math.h>
#include <time.h>

#include <esp_task_wdt.h>
#include <driver/i2c.h>

#include "drv/ws2812.h"
#include "hw/lp.h"
#include "sys/kernel.h"
#include "sys/task.h"

static ws2812_t ws2812 = {
    .led_count = 16,
    .gpio = LP_LED_GPIO
};

static void start_task_led(void)
{
    if (ws2812_init(&ws2812) == NEBULA_OK)
    {
        ws2812_clear(&ws2812, true);

        lp_t* lp = NULL;
        if (!lp_init(&ws2812, &lp))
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

void app_main(void)
{
    srand(time(NULL));
    esp_task_wdt_deinit();

    start_task_led();
    // start_task_pio();
}