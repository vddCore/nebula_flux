idf_component_register(
    SRCS "drv/iicxp/iicxp.c"
         "drv/ws2812/ws2812.c"
         "sys/task/task_iicxp.c"
         "sys/task/task_led.c"
         "sys/lp/lp.c"
         "sys/kernel.c"
    INCLUDE_DIRS "include"
)
