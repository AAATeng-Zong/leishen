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
int signal = 3;
/*
 * 当前流水灯模式
 */
static led_mode_t current_mode = LED_MODE_SINGLE;
/*
保存上一次信号

用于检测状态切换
*/
static int old_signal = -1;

/*
记录流水灯位置
1~4对应LED1~LED4
*/
static uint8_t step = 1;
/*
非阻塞计时
*/
static uint32_t last_time = 0;
/*
间隔时间
*/
static uint32_t delay_time = 250;

/*
 * 根据当前模式运行
 */
void led_state_update(void)
{

    /*
     * 根据遥控信号改变状态
     */
     /*
    一、检测遥控信号变化,如果改变，切换状态
    */
    if(signal != old_signal)
{
    switch(signal)
    {
        case 0:
            current_mode = LED_MODE_IDLE;

            break;

        case 1:
            current_mode = LED_MODE_SINGLE;

            break;

        case 2:
            current_mode = LED_MODE_DOUBLE;

            break;
        case 3:

            current_mode = LED_MODE_ALL;

            break;

        default:

            break;

    }
    step=1;

    old_signal=signal;
}
     /*
     二、非阻塞计时,没到时间直接退出

     */

    if(HAL_GetTick() - last_time < delay_time)
         {

         return;

         }


        last_time = HAL_GetTick();

    /*
     * 执行对应状态
     */
    switch(current_mode)
    {
        /*空闲模式，全部关闭*/
        case LED_MODE_IDLE:


            led_off(1);
            led_off(2);
            led_off(3);
            led_off(4);


            break;
        /*
         * 模式单灯流水：
         * LED1→LED4依次亮
         */
        case LED_MODE_SINGLE:
        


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
                led_on(step);
                
                step++;
                if(step > 4)
            {

                step = 1;

            }
            delay_time=250;
            break;
        
           
        
        /*
         * 模式2：
         * 两个两个亮
         */
        case LED_MODE_DOUBLE:


            led_off(1);
            led_off(2);
            led_off(3);
            led_off(4);

        if(step == 1)
         {

            led_on(1);
            led_on(2);

            step = 2;

        }
        else
        {
            led_on(3);
            led_on(4);

            step = 1;

        }

            delay_time=500;

            break;

        /*
         * 模式3：
         * 四个一起亮灭
         */
        case LED_MODE_ALL:
    {
            static uint8_t flag = 0;

        if(flag == 0)
        {
            led_on(1);
            led_on(2);
            led_on(3);
            led_on(4);
            flag = 1;

        }
         else
         {

                led_off(1);
                led_off(2);
                led_off(3);
                led_off(4);
                flag = 0;

         }

            delay_time = 500;

            break;
    }
        default:

            break;

    }

}