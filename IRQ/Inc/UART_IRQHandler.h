#ifndef __UART_IRQHandler_H
#define __UART_IRQHandler_H

#include "main.h"

void UART_Start_Receive(void);
void VOFA_SendFloat(float value);

/* 蜂鸣器触发计数(在 UART 回调中累加,供其它模块读取) */
extern volatile uint32_t Beep_Trigger;

#endif