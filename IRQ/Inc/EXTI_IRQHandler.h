#ifndef EXTI_IRQHandler_H
#define EXTI_IRQHandler_H

/*-------------------------Include---------------------*/
#include "main.h"
extern volatile uint8_t Beep_Trigger;
/*按键状态*/
extern volatile uint8_t Key_Pressed;
/*按键按下的时间*/
extern volatile uint32_t Key_PressStart;
/*是否已经判断为长按*/
extern volatile uint8_t LongPressHandled;

void HAL_GPIO_EXIT_Callback(uint16_t GPIO_PIN);

#endif