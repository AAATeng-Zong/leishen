#ifndef __ALARM_SYS_H
#define __ALARM_SYS_H

#include "stdint.h"

//三种模式
#define MODE_STANDBY    0   //待机
#define MODE_RUN        1   //正常流水灯
#define MODE_ALARM      2   //报警加速+蜂鸣

#define LED_COUNT   4U
#define DELAY_MS    500U
#define BEEP_MS     300U

//函数声明
void blink_led(uint8_t led_num, uint16_t times, uint32_t delay_ms);
void beep(uint32_t beep_ms);
void alarm_sys_func(uint8_t mode);

#endif