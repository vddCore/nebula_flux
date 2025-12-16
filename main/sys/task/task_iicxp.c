#include <esp_task.h>

void task_iicxp(void* arg)
{
    while (true)
    {
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}