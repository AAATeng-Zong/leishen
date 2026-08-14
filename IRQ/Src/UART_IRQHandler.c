#include "UART_IRQHandler.h"
#include <string.h>

uint8_t rx_buffer[100] = {0};
uint8_t tx_buffer[100] = {0};

/* 蜂鸣器触发计数:收到有效帧时累加,供其它模块读取后处理 */
volatile uint32_t Beep_Trigger = 0;

/* 开启空闲中断 + DMA 接收(收满或空闲时触发 HAL_UARTEx_RxEventCallback) */
void UART_Start_Receive(void)
{
    HAL_UARTEx_ReceiveToIdle_DMA(&huart1, rx_buffer, sizeof(rx_buffer));
    __HAL_DMA_DISABLE_IT(huart1.hdmarx, DMA_IT_HT);
}

/* 通过 VOFA+ JustFloat 协议发送一个 float */
void VOFA_SendFloat(float value)
{
    uint8_t tail[4] = {0x00, 0x00, 0x80, 0x7F};

    memcpy(tx_buffer, &value, sizeof(float));          /* float 数据 */
    memcpy(tx_buffer + sizeof(float), tail, 4);        /* JustFloat 包尾 */
    HAL_UART_Transmit_DMA(&huart1, tx_buffer, 8);      /* 共 8 字节 */
}

/* 空闲中断回调:使用 ReceiveToIdle_DMA 时由 HAL 调用 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart->Instance == USART1)
    {
        if (rx_buffer[0] == 0xFF)
        {
            for (uint16_t i = 1; i < Size; i++)
            {
                if (rx_buffer[i] == 1)
                {
                    Beep_Trigger++;
                }
            }
        }

        /* 重新开启 DMA 接收 */
        HAL_UARTEx_ReceiveToIdle_DMA(&huart1, rx_buffer, sizeof(rx_buffer));
        __HAL_DMA_DISABLE_IT(huart1.hdmarx, DMA_IT_HT);
    }
}
