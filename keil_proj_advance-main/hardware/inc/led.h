/**
 * @file    led.h
 * @brief   LED 驱动头文件。
 *          头文件放声明和宏，具体实现放在 led.c。
 */
#ifndef LED_H
#define LED_H

#include "stm32h7xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 宏定义：给 LED 使用的端口和引脚起名字 */
#define LED_GPIO_PORT GPIOB
#define LED1_PIN      GPIO_PIN_3
#define LED2_PIN      GPIO_PIN_4
#define LED3_PIN      GPIO_PIN_5
#define LED4_PIN      GPIO_PIN_6

/* 种子工程先提供无参数版本，只操作 LED1；题目 1 将其扩展为带编号参数版本 */
void led_on(uint8_t led_num);
void led_off(uint8_t led_num);
/**
 * @brief  根据编号点亮或熄灭LED (带安全检查的统一接口)
 * @param  led_num: 0 代表系统默认单灯 (映射到LED1); 1~4 代表具体 LED
 * @param  is_on:   1 代表点亮, 0 代表熄灭
 */
static inline void led_ctl(uint8_t led_num, uint8_t is_on)
{
    // 越界检查：仅允许 0~4 之间（0是系统默认灯，1~4是物理灯）
    if (led_num <= 4) 
    {
        if (is_on == 1) {
            led_on(led_num);
        } else {
            led_off(led_num);
        }
    }
    // 若传入的是 5, 6 等非法编号，跳过上面的 if，不操作引脚（满足要求3）
}
/* ========== 新增：流水灯函数声明 ========== */
void all_led_off(void);
void led_water_light(void);
#ifdef __cplusplus
}
#endif

#endif /* LED_H */
