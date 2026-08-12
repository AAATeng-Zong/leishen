#ifndef TIM_IRQHandler_H
#define TIM_IRQHandler_H


#include "main.h"
#include "tim.h"


void TIM_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);


/*重新开始呼吸灯*/
void TIM_Breath_Reset(void);


#endif
