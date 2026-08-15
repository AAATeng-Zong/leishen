/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "can.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Beep.h"
#include "Led.h"
#include "EXTI_IRQHandler.h"
#include "TIM_IRQHandler.h"
#include "UART_IRQHandler.h"
#include "CAN_IRQHandler.h"
#define LONG_PRESS_TIME 1000

volatile uint8_t system_state=STATE_IDLE;
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
uint8_t pin_state=0;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
float sine_value=0.0f;

float sine_phase=0.0f;

uint32_t sine_last_tick=0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_USART1_UART_Init();
  MX_CAN1_Init();
  /* USER CODE BEGIN 2 */
  Beep_Init();
  UART_Start_Receive();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
     //led_water();
		 //pin_state=HAL_GPIO_ReadPin(INPUT_1_GPIO_Port,INPUT_1_Pin);
     if(Beep_Trigger!=0)
     {
      uint8_t beep_times=Beep_Trigger;
      Beep_Trigger=0;

      Beep_Alarm(beep_times);       //阻塞响 beep_times 声

      if(CAN_Reply)                 //响完后回消息
      {
       CAN_Reply=0;
       uint8_t reply[8]={'O','K',0,0,0,0,0,0};
       CAN_SendExtData(0x02010101,reply,2);   //回 0x02010101，DLC=2，发"OK"
      }
     }

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    /*-----------------判断是否正在按下---------------*/
    //if(Key_Pressed)
    //{
      /*按键仍然按下，pc10由于上拉，所以按下时为0*/
      //if(HAL_GPIO_ReadPin(INPUT_1_GPIO_Port,INPUT_1_Pin)==GPIO_PIN_RESET)
       //{
        /** 判断是否达到长按时间*/
        //if ((!LongPressHandled) &&
        //(HAL_GetTick() - Key_PressStart >= LONG_PRESS_TIME))
        //{
           /* 长按 → 流水灯 */
        //system_state =STATE_WATER;

        //LongPressHandled = 1;

         /* LED3、LED4关闭 */
       // TIM_Breath_Reset();

        /* 状态切换蜂鸣器 */
        //Beep_Alarm(2);
       // }
    //  }

      /*按下松开*/
      //else
      // {
      //   uint32_t press_time;

      //   press_time=HAL_GetTick()-Key_PressStart;

      //   press_time=0;

      //   if (!LongPressHandled)
      //   {
      //     if (press_time<LONG_PRESS_TIME)
      //     {
      //       /*短按->呼吸灯*/
      //       system_state=STATE_BREATH;

      //       /*LED1、LED2关闭*/
      //       led_all_off();
      //       /*从0%重新开始呼吸*/
      //       TIM_Breath_Reset();
      //       /*状态切换蜂鸣器*/
      //       Beep_Alarm(1);
      //     }
          
  //       }
  //       LongPressHandled=0;
        

  //     }

  //   }

  switch (system_state)
  {
  
    led_all_off();
  //   __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,0);
  //   __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,0);
  //   break;

   case STATE_WATER:
  // __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,0);
  // __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,0);
  led_water();
  break;

  case STATE_IDLE:
  default:
    led_all_off();
    break;
  }

  if(CAN_Led_Reply)
  {
    CAN_Led_Reply=0;
    uint8_t reply[8]={'O','K',(system_state==STATE_WATER)?1:0,0,0,0,0,0};
    CAN_SendExtData(0x02010201,reply,3);
  }








  // case STATE_BREATH:

  // led_all_off();
  // break;


  // default:
  // system_state=STATE_IDLE;
  //   break;
  // }

  // if(HAL_GetTick()-sine_last_tick>=10)
  // {
  //   sine_last_tick=HAL_GetTick();
    
  //   sine_value=sinf(sine_phase);

  //   VOFA_SendFloat(sine_value);

  //   sine_phase+=0.0628f;

  //   if(sine_phase>=6.283185f)
  //   {
  //     sine_phase-=6.283185f;
  //   }

  // }


 }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 25;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM1 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM1)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */
  TIM_TIM_PeriodElapsedCallback(htim);
  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
