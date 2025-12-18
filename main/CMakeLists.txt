idf_component_register(
    SRCS "drv/ws2812/ws2812.c"
         "hw/lp/lp.c"
         "sys/task/task_led.c"
         "sys/kernel.c"
    INCLUDE_DIRS "include"
)
