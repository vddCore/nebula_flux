#ifndef NEBULA_FLUX_SYS_TASK_H
#define NEBULA_FLUX_SYS_TASK_H

#include <esp_task.h>

#define TASK_MSLEEP(ms) \
    vTaskDelay(pdMS_TO_TICKS(ms))

void task_led(void* arg);

#endif //NEBULA_FLUX_SYS_TASK_H