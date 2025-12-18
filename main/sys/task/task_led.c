#include <math.h>

#include "hw/lp.h"
#include "sys/task.h"

void task_led(void* arg)
{
    lp_t* lp = arg;
    float t = 0;

    lp_statbar_pixel(lp, 0, 0, 127, 0);
    for (uint8_t i = 0; i < lp->progbar->pixel_count; i++) {
        lp_progbar_pixel(lp, i, 255, 0, 255);
    }

    while (true)
    {
        // lp_statbar_pixel(lp, 1, simulate_hdd_activity(), 0, 0);

        for (uint8_t x = 0; x < lp->progbar->pixel_count; x++)
        {
            lp_progbar_opacity(lp, (lp->progbar->pixel_count - x - 1), 32 * sinf(x + (t + 4.667) / 3));
        }

        lp_render(lp);
        t += 0.3f;

        TASK_MSLEEP(32);
    }
}