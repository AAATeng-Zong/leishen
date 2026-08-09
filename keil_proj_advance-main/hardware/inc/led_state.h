#ifndef LED_STATE_H
#define LED_STATE_H

#include "stm32h7xx_hal.h"

/* * 流水灯状态定义 */
/*
    LED工作模式

    0:空闲
    1:单灯流水
    2:双灯
    3:全部亮灭
*/
typedef enum
{
    LED_MODE_IDLE = 0,

    LED_MODE_SINGLE,

    LED_MODE_DOUBLE,

    LED_MODE_ALL

}led_mode_t;
/* * 状态机运行函数 */
void led_state_update(void);

/* * 模拟遥控器信号 * * 0 1 2 */
extern int signal;

#endif