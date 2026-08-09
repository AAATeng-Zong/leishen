/**
 * @file    led_flow.c
 * @brief   流水灯配置与状态机实现（参考实现）。
 */
#include "led_flow.h"
#include "led.h"
/* 模块内部保存当前配置，外部不能直接访问 */
static led_flow_config current_config;

void config_apply(led_flow_config config)
{
    /* 暂时采用结构体整体传参，把配置复制到 static 结构体 */
    current_config = config;
}
/**公共流水灯函数*main只调用它*内部负责LED控制 */
void blink(void)
{
    uint8_t i;
    for(i = 0; i < LED_FLOW_STEP_COUNT; i++)
    {
        // 点亮当前LED

        led_on(current_config.steps[i].led_num);

        HAL_Delay(current_config.steps[i].on_ms);

        // 熄灭当前LED

        led_off(current_config.steps[i].led_num);

        HAL_Delay(current_config.steps[i].off_ms);
    }
}