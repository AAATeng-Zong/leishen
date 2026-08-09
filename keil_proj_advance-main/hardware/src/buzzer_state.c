#include "buzzer_state.h"
#include "buzzer.h"
#include "led_state.h"

/*
    一次鸣叫配置
    on_time:
        响多久

    off_time:
        停多久
*/
typedef struct
{

    uint16_t on_time;

    uint16_t off_time;


}buzzer_config_t;
/*
    长鸣配置

    signal=2
*/
static buzzer_config_t long_beep =
{

    200,

    800

};
/*
    短鸣配置

    signal=3
*/
static buzzer_config_t short_beep =
{

    50,

    100

};
/*
    当前蜂鸣器配置
*/
static buzzer_config_t current_config;

/*
    时间记录
*/
static uint32_t buzzer_tick = 0;

/*
    蜂鸣器状态

    0 关闭
    1 响

*/
static uint8_t buzzer_status = 0;
/*
    保存之前模式

    用于检测切换
*/
static int old_signal = -1;
void buzzer_update(void)
{
    /*
        检测模式变化

        切换立即停止蜂鸣器
    */
if(signal != old_signal)
    {

        buzzer_off();

        buzzer_status = 0;

        buzzer_tick = HAL_GetTick();

        old_signal = signal;

    }
     /*
        0:
        IDLE,蜂鸣器不响
        1:
        单灯流水
        都不响
     */
    if(signal == 0 || signal == 1)
    {

        buzzer_off();

        return;

    }
/*
        选择蜂鸣器节奏
    */

    if(signal == 2)
    {

        current_config = long_beep;

    }


    else if(signal == 3)
    {

        current_config = short_beep;

    }


    else
    {

        buzzer_off();

        return;

    }
    /*
        非阻塞蜂鸣器状态机

    */
   if(buzzer_status == 0)
    {
        /*
            当前关闭，等待停止时间结束

        */
        if(HAL_GetTick() - buzzer_tick 
            >= current_config.off_time)
        {

            buzzer_on();

            buzzer_status = 1;

            buzzer_tick = HAL_GetTick();

        }
    }
 else
    {
        /*当前鸣叫，判断是否停止 */

        if(HAL_GetTick() - buzzer_tick
            >= current_config.on_time)
        {

            buzzer_off();

            buzzer_status = 0;

            buzzer_tick = HAL_GetTick();

        }

    }

}