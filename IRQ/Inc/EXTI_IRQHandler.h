#ifndef EXTI_IRQHandler_H
#define EXTI_IRQHandler_H

/*-------------------------Include---------------------*/
#include "main.h"

/* 按键的按下/松开检测已移到 main.c 主循环中做软件消抖,
   本文件只保留 EXTI 中断回调入口(定义见 EXTI_IRQHandIer.c) */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);

#endif