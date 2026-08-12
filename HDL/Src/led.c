#include "led.h"


void led_all_off(void)
{
    LED_OFF(1);
    LED_OFF(2);
}

/*流水灯*/
void led_water(void)
{
    static uint32_t last_tick=0;
    static uint8_t step=0;

    /*每隔200ms左右换一次*/
    if(HAL_GetTick()-last_tick<200)
    {
        return;
    }

    last_tick=HAL_GetTick();

    switch(step)
    {
        case 0:
        /*LED1亮，LED2熄灭*/
        LED_ON(1);
        LED_OFF(2);
        step=1;
        break;

        case 1:
        /*两个都灭*/
        LED_OFF(1);
        LED_OFF(2);
        step=2;
        break;

        case 2:
        /*LED1灭，LED2亮*/
        LED_OFF(1);
        LED_ON(2);
        step=3;
        break;

        case 3:
        /*两个都灭*/
        LED_OFF(1);
        LED_OFF(2);
        step=0;
        break;


      default:
          step=0;
          break;
    }


}