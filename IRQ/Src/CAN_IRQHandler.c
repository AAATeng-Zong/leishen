#include "CAN_IRQHandler.h"

CAN_RxHeaderTypeDef RxHeader;
uint8_t RxData[8];

volatile uint8_t CAN_Reply = 0;   // 需要回消息的标志
volatile uint8_t CAN_Led_Reply = 0;
//发送一条扩展帧数据
HAL_StatusTypeDef CAN_SendExtData(uint32_t id, uint8_t *data, uint8_t len)
{
    CAN_TxHeaderTypeDef TxHeader;
    uint32_t TxMailbox;

    TxHeader.StdId  = 0;
    TxHeader.ExtId  = id;           // 扩展帧 29 位 ID
    TxHeader.IDE    = CAN_ID_EXT;   // 扩展帧
    TxHeader.RTR    = CAN_RTR_DATA; // 数据帧
    TxHeader.DLC    = len;          // 数据段长度 0~8
    TxHeader.TransmitGlobalTime = DISABLE;

    return HAL_CAN_AddTxMessage(&hcan1, &TxHeader, data, &TxMailbox);
}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    //确保是CAN1触发的中断
    if(hcan->Instance == CAN1)
    {
        //从FIFO 0 把数据捞出来，存到 RxData 数组里
        if(HAL_CAN_GetRxMessage(hcan,CAN_RX_FIFO0,&RxHeader,RxData) == HAL_OK)
        {
            //收到扩展帧 0x01020101：data[0]是几就响几声，响完回消息
            if(RxHeader.IDE == CAN_ID_EXT && RxHeader.ExtId == 0x01020101)
            {
                Beep_Trigger = RxData[0];   // 响 data[0] 次
                CAN_Reply    = 1;           // 响完回消息
            }
            else if(RxHeader.ExtId==0x01020201)
            {
                system_state=(RxData[0]==1)?STATE_WATER:STATE_IDLE;
                CAN_Led_Reply=1;
            }
        }
    }else if(hcan->Instance==CAN2)
    {
        if(HAL_CAN_GetRxMessage(hcan,CAN_RX_FIFO0,&RxHeader,RxData)==HAL_OK)
        {
            //处理CAN2的消息
        }
    }
}
