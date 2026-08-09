/**
 * @file    led.c
 * @brief   LED 驱动实现文件。
 */
#include "led.h"

/* 点亮指定LED灯 */
void led_on(uint8_t led_num)
{
    if (led_num > 4) { 
        return; 
    }
    // 对应要求1：支持 LED1 ~ LED4
    // 利用 switch 语句，把 0 透传给 1，满足 main.c 调用 led_on(0U) 的要求
    switch(led_num)
    {
        case 0:         // 这里没有 break，程序会继续往下执行到 case 1
        case 1: 
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED1_PIN, GPIO_PIN_SET); // 控制物理引脚 PB3
            break;
        case 2: 
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED2_PIN, GPIO_PIN_SET); // 控制物理引脚 PB4
            break;
        case 3: 
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED3_PIN, GPIO_PIN_SET); // 控制物理引脚 PB5
            break;
        case 4: 
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED4_PIN, GPIO_PIN_SET); // 控制物理引脚 PB6
            break;
        default:
            break;
    }
}

/* 熄灭 指定LED灯 */
void led_off(uint8_t led_num)
{
if (led_num > 4) { 
        return; 
    }

    switch(led_num)
    {
        case 0:         // 同样，0号透传给1号
        case 1: 
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED1_PIN, GPIO_PIN_RESET); // 熄灭 PB3
            break;
        case 2: 
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED2_PIN, GPIO_PIN_RESET); // 熄灭 PB4
            break;
        case 3: 
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED3_PIN, GPIO_PIN_RESET); // 熄灭 PB5
            break;
        case 4: 
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED4_PIN, GPIO_PIN_RESET); // 熄灭 PB6
            break;
        default:
            break;
    }
}
