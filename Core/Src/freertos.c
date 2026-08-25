/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * File Name          : freertos.c
 * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "OLED.h"
#include "usart.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for DataPrcsTask */
osThreadId_t DataPrcsTaskHandle;
const osThreadAttr_t DataPrcsTask_attributes = {
  .name = "DataPrcsTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for BtnCntQueue */
osMessageQueueId_t BtnCntQueueHandle;
const osMessageQueueAttr_t BtnCntQueue_attributes = {
  .name = "BtnCntQueue"
};
/* Definitions for UARTMsgQueue */
osMessageQueueId_t UARTMsgQueueHandle;
const osMessageQueueAttr_t UARTMsgQueue_attributes = {
  .name = "UARTMsgQueue"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDataPrcsTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* Hook prototypes */
void configureTimerForRunTimeStats(void);
unsigned long getRunTimeCounterValue(void);

/* USER CODE BEGIN 1 */
/* Functions needed when configGENERATE_RUN_TIME_STATS is on */
__weak void configureTimerForRunTimeStats(void) {}

__weak unsigned long getRunTimeCounterValue(void) { return 0; }
/* USER CODE END 1 */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of BtnCntQueue */
  BtnCntQueueHandle = osMessageQueueNew (5, sizeof(uint16_t), &BtnCntQueue_attributes);

  /* creation of UARTMsgQueue */
  UARTMsgQueueHandle = osMessageQueueNew (5, sizeof(char), &UARTMsgQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of DataPrcsTask */
  DataPrcsTaskHandle = osThreadNew(StartDataPrcsTask, NULL, &DataPrcsTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDataPrcsTask */
/**
* @brief Function implementing the DataPrcsTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartDataPrcsTask */
void StartDataPrcsTask(void *argument)
{
  /* USER CODE BEGIN StartDataPrcsTask */
  /* Infinite loop */
  for(;;)
  {
    uint16_t BtnCnt;
    osMessageQueueGet(BtnCntQueueHandle, &BtnCnt, 0, osWaitForever);
    OLED_ShowNum(2, 8, osMessageQueueGetCount(BtnCntQueueHandle), 1);
    OLED_ShowString(3, 1, "Data Processing.");
    HAL_Delay(2000);    //此处用延时函数模拟数据处理
    OLED_ShowString(3, 1, "                ");
    OLED_ShowNum(1, 8, BtnCnt, 5);
    char txt[128];
    int len = snprintf(txt, sizeof(txt), "BtnCnt: %u\r\n", BtnCnt);
    HAL_UART_Transmit(&huart1, (uint8_t*)txt, len, HAL_MAX_DELAY);
  }
  /* USER CODE END StartDataPrcsTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

