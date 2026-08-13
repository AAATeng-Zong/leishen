#include "EXTI_IRQHandler.h"

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  /* 按键的按下/松开检测已移到 main.c 主循环中做软件消抖,
     这里不再承担按键判定逻辑,避免中断与主循环竞争导致长短按误判 */
  (void)GPIO_Pin;
}