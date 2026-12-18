/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include<string.h>
#include<stdio.h>
#include "drv8833.h"
#include "steering_engine.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define RC_FRAME_LENGTH 18u
#define  SBUS_RX_BUF_NUM 18
#define  COUNT_MID 20

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
int mg996r_angle_vertival=2500;


//定义结构体
typedef __packed struct
{
  struct
  {
    volatile uint16_t ch0;
    volatile uint16_t ch1;
    volatile uint16_t ch2;
    volatile uint16_t ch3;
    volatile uint8_t s1;
    volatile uint8_t s2;
  }rc;
  struct
  {
    int16_t x;
    int16_t y;
    int16_t z;
    uint8_t press_l;
    uint8_t press_r;
  }mouse;
  struct
  {
    uint16_t v;
  }key;
}RC_Ctl_t;




//使用结构体
/* ----------------------- Internal Data ----------------------------------- */
volatile unsigned char sbus_rx_buffer[18]; // sbus

static RC_Ctl_t RC_CtrlData;


//数据的解析函数
void RemoteDataProcess(uint8_t *pData) {
  if(pData == NULL)
  {
    return;
  }

  RC_CtrlData.rc.ch0 = ((int16_t)pData[0] | ((int16_t)pData[1] << 8)) & 0x07FF;
  RC_CtrlData.rc.ch1 = (((int16_t)pData[1] >> 3) | ((int16_t)pData[2] << 5))
 & 0x07FF;
  RC_CtrlData.rc.ch2 = (((int16_t)pData[2] >> 6) | ((int16_t)pData[3] << 2) |
  ((int16_t)pData[4] << 10)) & 0x07FF;
  RC_CtrlData.rc.ch3 = (((int16_t)pData[4] >> 1) | ((int16_t)pData[5]<<7)) &
 0x07FF;

  RC_CtrlData.rc.s1 = ((pData[5] >> 4) & 0x000C) >> 2;
  RC_CtrlData.rc.s2 = ((pData[5] >> 4) & 0x0003);
  RC_CtrlData.mouse.x = ((int16_t)pData[6]) | ((int16_t)pData[7] << 8);
  RC_CtrlData.mouse.y = ((int16_t)pData[8]) | ((int16_t)pData[9] << 8);
  RC_CtrlData.mouse.z = ((int16_t)pData[10]) | ((int16_t)pData[11] << 8);
  RC_CtrlData.mouse.press_l = pData[12];
  RC_CtrlData.mouse.press_r = pData[13];
  RC_CtrlData.key.v = ((int16_t)pData[14]);
}
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

//DMA接收中断函数
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{

  if (huart->Instance == USART3)
  {
  //数据处理
    RemoteDataProcess(sbus_rx_buffer);
  }
  // 重新启动DMA接收
    HAL_UART_Receive_DMA(&huart3, sbus_rx_buffer,18 );


}
static void RC_Init(void)
{
  // 清零遥控器数据
  memset(&RC_CtrlData, 0, sizeof(RC_CtrlData));


  // 启动DMA接收
  HAL_UART_Receive_DMA(&huart3, sbus_rx_buffer, SBUS_RX_BUF_NUM);
}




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
  MX_USART3_UART_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM5_Init();
  MX_TIM8_Init();
  /* USER CODE BEGIN 2 */
  DRV8833_Init();
  Steering_engine_init();



  RC_Init();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

    //实现小车的控制

    // s2=1时，控制电机，即车的移动
      if (RC_CtrlData.rc.ch3>1124&&RC_CtrlData.rc.s2==1) {
        Forward(30,30,30,30);
      }
      else if (RC_CtrlData.rc.ch3<924&&RC_CtrlData.rc.s2==1) {
        Backward(30,30,30,30);
      }
      else if (RC_CtrlData.rc.ch2>1124&&RC_CtrlData.rc.s2==1) {
        Move_Left(30,30,30,30);
      }
      else if (RC_CtrlData.rc.ch2<924&&RC_CtrlData.rc.s2==1) {
        Move_Right(30,30,30,30);
      }
      else if (RC_CtrlData.rc.ch0>1124&&RC_CtrlData.rc.s2==1) {
        Turn_Right(20,20,20,20);
      }
      else if (RC_CtrlData.rc.ch0<924&&RC_CtrlData.rc.s2==1) {
        Turn_Left(20,20,20,20);
      }
      else if (RC_CtrlData.rc.ch3>924&&RC_CtrlData.rc.ch3<1124&&RC_CtrlData.rc.s2==1) {
        Brake();
      }

    //左边控制杆子上升，s1控制夹子，channel1控制机械臂俯仰
      else if (RC_CtrlData.rc.ch3>1124&&RC_CtrlData.rc.s2==3) {
        Move_UP(60);
      }
      else if (RC_CtrlData.rc.ch3>924&&RC_CtrlData.rc.ch3<1000&&RC_CtrlData.rc.s2==3) {
        Move_UP(20);
      }
     else if (RC_CtrlData.rc.ch3<924&&RC_CtrlData.rc.s2==3) {
       UD_Brake();
     }

      //ch1
      else if (RC_CtrlData.rc.ch1>1024&&RC_CtrlData.rc.s2==3) {
        for (;mg996r_angle_vertival>500&&RC_CtrlData.rc.ch1>1024;mg996r_angle_vertival--) {
          __HAL_TIM_SET_COMPARE(&htim5,TIM_CHANNEL_3,mg996r_angle_vertival);
          HAL_Delay(5);
        }
      }
      else if (RC_CtrlData.rc.ch1<1024&&RC_CtrlData.rc.s2==3) {
        for (;mg996r_angle_vertival<2500&&RC_CtrlData.rc.ch1<1024;mg996r_angle_vertival++) {
          __HAL_TIM_SET_COMPARE(&htim5,TIM_CHANNEL_3,mg996r_angle_vertival);
          HAL_Delay(5);
        }
      }
      else if (RC_CtrlData.rc.s1==1&&RC_CtrlData.rc.s2==3) {
        Loosen();
      }
      else if(RC_CtrlData.rc.s1==3&&RC_CtrlData.rc.s2==3) {
        Grasp();
      }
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

  // 先将时钟源选择为内部时钟
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_SYSCLK;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 168;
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

#ifdef  USE_FULL_ASSERT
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
