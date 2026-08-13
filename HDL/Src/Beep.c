#include "Beep.h"

volatile uint8_t Beep_Trigger = 0;

void Beep_Init(void)
{
    BEEP_ON();
    HAL_Delay(200);
    BEEP_OFF();
    HAL_Delay(200);
    BEEP_ON();
    HAL_Delay(50);
    BEEP_OFF();
    HAL_Delay(50);
    BEEP_ON();
    HAL_Delay(50);
    BEEP_OFF();
    HAL_Delay(50);
}

void Beep_Alarm(uint8_t times)
{
    uint8_t i;
    for (i = 0; i < times; i++)
    {
        BEEP_ON();
        HAL_Delay(40);
        BEEP_OFF();
        HAL_Delay(40);
    }
}