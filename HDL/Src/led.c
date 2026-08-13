#include "led.h"


void led_all_off(void)
{
    LED_OFF(1);
    LED_OFF(2);
}

/*流水灯:两个灯交替点亮,任何时候一灯亮一灯灭*/
void led_water(void)
{
    static uint32_t last_tick=0;
    static uint8_t step=0;

    /*每隔300ms切换一次*/
    if(HAL_GetTick()-last_tick<300)
    {
        return;
    }

    last_tick=HAL_GetTick();

    if(step==0)
    {
        /*LED1亮，LED2灭*/
        LED_ON(1);
        LED_OFF(2);
        step=1;
    }
    else
    {
        /*LED1灭，LED2亮*/
        LED_OFF(1);
        LED_ON(2);
        step=0;
    }
}