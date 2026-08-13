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
    __HAL_DMA_DISABLE_IT(huart1.hdmarx,DMA_IT_HT);
}


void VOFA_SendFloat(float value)
{
    uint8_t tail[4]={0x00,0x00,0x80,0x7F};


    /*拼接float数据*/
    memcpy(tx_buffer,&value,sizeof(float));

    /*拼接VOFA+ JustFloat包尾*/
    memcpy(tx_buffer + sizeof(float),tail,4);

    /*总共发送8字节*/
    HAL_UART_Transmit_DMA(&huart1,tx_buffer,8);

}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance==USART1)
    {
        if (rx_buffer[0]==0xFF)
        {
            for(uint8_t i=1;i<5;i++)
            {
                if(rx_buffer[i]==1)
                {
                    Beep_Trigger++;
                }
            }
        
        }

        /*重新开启DMA接收*/
        HAL_UARTEx_ReceiveToIdle_DMA(&huart1,rx_buffer,sizeof(rx_buffer));
        __HAL_DMA_DISABLE_IT(huart1.hdmarx,DMA_IT_HT);
        
    }
}


void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef)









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