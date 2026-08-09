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
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED1_PIN, GPIO_PIN_RESET); // 控制物理引脚 PB3
            break;
        case 2: 
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED2_PIN, GPIO_PIN_RESET); // 控制物理引脚 PB4
            break;
        case 3: 
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED3_PIN, GPIO_PIN_RESET); // 控制物理引脚 PB5
            break;
        case 4: 
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED4_PIN, GPIO_PIN_RESET); // 控制物理引脚 PB6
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
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED1_PIN, GPIO_PIN_SET); // 熄灭 PB3
            break;
        case 2: 
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED2_PIN, GPIO_PIN_SET); // 熄灭 PB4
            break;
        case 3: 
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED3_PIN, GPIO_PIN_SET); // 熄灭 PB5
            break;
        case 4: 
            HAL_GPIO_WritePin(LED_GPIO_PORT, LED4_PIN, GPIO_PIN_SET); // 熄灭 PB6
            break;
        default:
            break;
    }
}
/**
 * @brief 关闭全部LED
 */
void all_led_off(void)
{
    HAL_GPIO_WritePin(LED_GPIO_PORT,LED1_PIN,GPIO_PIN_SET);

    HAL_GPIO_WritePin(LED_GPIO_PORT,LED2_PIN,GPIO_PIN_SET);

    HAL_GPIO_WritePin(LED_GPIO_PORT,LED3_PIN,GPIO_PIN_SET);

    HAL_GPIO_WritePin(LED_GPIO_PORT,LED4_PIN,GPIO_PIN_SET);
}
/**
 * @brief 流水灯函数
 *
 * LED1 -> LED2 -> LED3 -> LED4
 *
 */
void led_water_light(void)
{
    uint8_t i;
    for(i = 1; i <= 4; i++)
    {
        // 先关闭所有灯
        led_off(1);
        led_off(2);
        led_off(3);
        led_off(4);
        // 点亮当前灯
        led_on(i);
        // 延时
        HAL_Delay(250);
    }
    // 一轮结束关闭全部
    all_led_off();

}