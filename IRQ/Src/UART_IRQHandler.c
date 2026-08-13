#include "UART_IRQHandler.h"
#include "EXTI_IRQHandler.h"

uint8_t rx_buffer[100]={0};
uint8_t tx_buffer[100]={0};


void UART_Start_Receive(void)
{

    // HAL_UART_Receive_IT(&huart1,rx_buffer,5);
    //HAL_UARTEx_ReceiveToIdle_IT(&huart1,rx_buffer,sizeof(rx_buffer));
    //HAL_UART_Receive_DMA(&huart1,rx_buffer,5);
    HAL_UARTEx_ReceiveToIdle_DMA(&huart1,rx_buffer,sizeof(rx_buffer));

}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(rx_buffer[0]==0xFF)
    {
        for(uint8_t i=1;i<5;i++)
        {
            if(rx_buffer[i]==1)
            {
                Beep_Trigger++;
            }
        }
        //HAL_UART_Receive_IT(&huart1,rx_buffer,5);
        HAL_UART_Receive_DMA(&huart1,rx_buffer,5);
    }

}


void HAL_UARTX_RXEventCallback(UART_HandleTypeDef *huart,uint16_t size)
{
    if(huart->Instance==USART1)
    {

        if(rx_buffer[0]==0xFF)
        {
            for(uint8_t i=1;i<size;i++)
            {
                if(rx_buffer[i]==1)
                {
                    Beep_Trigger++;
                }
            }
            HAL_UART_Transmit_DMA(&huart1,rx_buffer,size);
        }

        //HAL_UART_Receive_DMA(&huart1,rx_buffer,sizeof(rx_buffer));
        //HAL_UARTEx_ReceiveToIdle_IT(&huart1,rx_buffer,sizeof(rx_buffer));
        HAL_UARTEx_ReceiveToIdle_DMA(&huart1,rx_buffer,sizeof(rx_buffer));
    }
}