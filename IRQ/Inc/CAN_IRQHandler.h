#ifndef CAN_IRQHANDLER_H
#define CAN_IRQHANDLER_H

#include "EXTI_IRQHandler.h"
#include "main.h"
#include "can.h"

/*蜂鸣器响完后需要回消息的标志：1=回"OK"*/
extern volatile uint8_t CAN_Reply;
extern volatile uint8_t CAN_Led_Reply;
/*发送一条扩展帧数据*/
HAL_StatusTypeDef CAN_SendExtData(uint32_t id, uint8_t *data, uint8_t len);

#endif