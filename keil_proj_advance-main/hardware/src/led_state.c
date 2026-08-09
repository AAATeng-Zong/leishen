#include "led_state.h"
#include "led.h"
/*
 * 模拟遥控器
 *
 * 修改这里：
 *
 * 0：逐个亮
 * 1：两个亮
 * 2：全部亮
 *
 */
int signal = 2;
/*
 * 当前流水灯模式
 */
static led_mode_t current_mode = LED_MODE_SINGLE;
/*
 * 根据当前模式运行
 */
void led_state_update(void)
{

    /*
     * 根据遥控信号改变状态
     */
    switch(signal)
    {
        case 0:
            current_mode = LED_MODE_SINGLE;

            break;

        case 1:
            current_mode = LED_MODE_DOUBLE;

            break;

        case 2:
            current_mode = LED_MODE_ALL;

            break;

        default:

            break;

    }

    /*
     * 执行对应状态
     */
    switch(current_mode)
    {
        /*
         * 模式1：
         * LED1→LED4依次亮
         */
        case LED_MODE_SINGLE:
        {

            uint8_t i;

            for(i=1;i<=4;i++)
            {
                /*
                 * 关闭全部
                 */
                led_off(1);
                led_off(2);
                led_off(3);
                led_off(4);
                /*
                 * 点亮当前灯
                 */
                led_on(i);
                HAL_Delay(250);
            }
            break;
        }
        /*
         * 模式2：
         * 两个两个亮
         */
        case LED_MODE_DOUBLE:


            led_off(1);
            led_off(2);
            led_off(3);
            led_off(4);


            led_on(1);
            led_on(2);


            HAL_Delay(500);


            led_off(1);
            led_off(2);


            led_on(3);
            led_on(4);


            HAL_Delay(500);


            break;

        /*
         * 模式3：
         * 四个一起亮灭
         */
        case LED_MODE_ALL:


            led_on(1);
            led_on(2);
            led_on(3);
            led_on(4);

            HAL_Delay(500);

            led_off(1);
            led_off(2);
            led_off(3);
            led_off(4);

            HAL_Delay(500);

            break;

        default:

            break;

    }

}