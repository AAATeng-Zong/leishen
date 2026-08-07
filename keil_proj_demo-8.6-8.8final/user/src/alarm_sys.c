#include "alarm_sys.h"
#include "led.h"
#include "buzzer.h"
#include "stm32f4xx_hal.h"

void blink_led(uint8_t led_num, uint16_t times, uint32_t delay_ms)
{
  uint16_t i = 0U;
  if (led_num > LED_COUNT)
  {
    return;
  }
  for (i = 0U; i < times; i++)
  {
    led_on(led_num);
    HAL_Delay(delay_ms);
    led_off(led_num);
    HAL_Delay(delay_ms);
  }
}

void beep(uint32_t beep_ms)
{
  buzzer_on();
  HAL_Delay(beep_ms);
  buzzer_off();
}

//系统总入口函数，switch‑case 处理三种模式
void alarm_sys_func(uint8_t mode)
{
    uint8_t current_led;
    switch(mode)
    {
        case MODE_STANDBY:
            //待机：灯熄灭、蜂鸣器关闭
            buzzer_off();
            for(current_led = 1;current_led <= LED_COUNT;current_led++)
            {
                led_off(current_led);
            }
            break;

        case MODE_RUN:
            //普通流水灯，延时270
            current_led = 1U;
            while (current_led <= LED_COUNT)
            {
                blink_led(current_led,6,270);
                current_led++;
            }
            break;

        case MODE_ALARM:
            //报警模式，流水灯加速延时100ms，循环结束蜂鸣器响一次
            current_led = 1U;
            while (current_led <= LED_COUNT)
            {
                blink_led(current_led,6,100);
                current_led++;
            }
            beep(BEEP_MS);
            break;
    }
}