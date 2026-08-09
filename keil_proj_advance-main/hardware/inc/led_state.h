#ifndef LED_STATE_H
#define LED_STATE_H

#include "stm32h7xx_hal.h"

/* * 流水灯状态定义 */
typedef enum
{

    LED_MODE_SINGLE = 0,    //逐个亮

    LED_MODE_DOUBLE,        //两个亮

    LED_MODE_ALL            //全部亮


}led_mode_t;

/* * 状态机运行函数 */
void led_state_update(void);

/* * 模拟遥控器信号 * * 0 1 2 */
extern int signal;

#endif