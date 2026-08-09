/**
 * @file    led_flow.h
 * @brief   流水灯配置与状态机公共接口（参考实现）。
 */
#ifndef LED_FLOW_H
#define LED_FLOW_H

#include "stm32h7xx_hal.h"

#define LED_FLOW_STEP_COUNT 4U

typedef struct
{
    uint8_t  led_num;//LED编号
    uint16_t on_ms;//点亮时间
    uint16_t off_ms;//熄灭时间
} led_step_config;

typedef struct
{
    led_step_config steps[LED_FLOW_STEP_COUNT];
} led_flow_config;

void config_apply(led_flow_config config);
/*公共流水灯函数*/
void blink(void);
#endif /* LED_FLOW_H */
