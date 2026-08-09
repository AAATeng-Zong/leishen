#ifndef BUZZER_STATE_H
#define BUZZER_STATE_H


#include "stm32h7xx_hal.h"


/*
    蜂鸣器状态更新函数

    在main的while(1)中周期调用
*/
void buzzer_update(void);



#endif