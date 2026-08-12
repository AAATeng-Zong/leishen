#include "EXTI_IRQHandler.h"

volatile uint8_t Key_Pressed=0;
volatile uint32_t Key_PressStart=0;
volatile uint8_t LongPressHandled=0;
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  if (GPIO_Pin==INPUT_1_Pin)
  {
    /*防止重复进入*/
    if (Key_Pressed==0)
    {
      Key_Pressed=1;
      /*记录按键按下的时间*/
      Key_PressStart=HAL_GetTick();
      /*还没有判断成长按*/
      LongPressHandled=0;
    }
    
  }
  
}