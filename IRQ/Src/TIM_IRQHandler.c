#include "TIM_IRQHandler.h"
#include "EXTI_IRQHandler.h"


uint16_t tim_count=0;

static uint8_t dir=1;

void TIM_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
 
    if(htim->Instance==TIM2)
    {

    if (system_state==STATE_BREATH)

    {
        if(dir==1)
       {
        tim_count++;

       }
       else
       {
        tim_count--;

       }
       if(tim_count>=1000)
       {
        dir=0;
       }
       else if(tim_count==0)
       {
        dir=1;
       }

       __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,tim_count);
       __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,tim_count);

    }
        
    else
    {
       __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,0);
       __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,0);
    }   

       
       
    }
}

/*重新进入呼吸机时，重新开始一个状态*/
void TIM_Breath_Reset(void)
{
    tim_count=0;
    dir=1;
     __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,0);
     __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,0);

}





