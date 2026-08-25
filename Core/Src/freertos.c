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
#include "queue.h"
#include "usart.h"
#include <stdint.h>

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
QueueSetHandle_t QueueSetHandle;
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
  QueueSetHandle = xQueueCreateSet(10);  // 队列集长度 > 两个队列长度和

  xQueueAddToSet(BtnCntQueueHandle, QueueSetHandle);
  xQueueAddToSet(UARTMsgQueueHandle, QueueSetHandle);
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
char chr;

void StartDataPrcsTask(void *argument)
{
  /* USER CODE BEGIN StartDataPrcsTask */
  OLED_Init();
  OLED_ShowString(1, 1, "BtnCnt :");
  OLED_ShowString(2, 1, "UARTChr:");
  HAL_UART_Receive_IT(&huart1, &chr, 1);
  /* Infinite loop */
  for(;;)
  {
    QueueSetMemberHandle_t ActivatedQueue = xQueueSelectFromSet(QueueSetHandle, portMAX_DELAY);

    if (ActivatedQueue == BtnCntQueueHandle) {
      uint16_t cnt = 0;
      xQueueReceive(BtnCntQueueHandle, &cnt, portMAX_DELAY);
      OLED_ShowNum(1, 10, cnt, 4);
    }else if (ActivatedQueue == UARTMsgQueueHandle) {
      uint8_t i;
      xQueueReceive(UARTMsgQueueHandle, &i, portMAX_DELAY);
      OLED_ShowString(2, 10, &chr);
    }
  }
  /* USER CODE END StartDataPrcsTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  if (GPIO_Pin == BTN_Pin) {
    static uint16_t BtnCnt = 0;
    BtnCnt ++;
    osMessageQueuePut(BtnCntQueueHandle, &BtnCnt, 0, 0);
  }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart == &huart1) {
    uint8_t i = 1;
    osMessageQueuePut(UARTMsgQueueHandle, &i, 0, 0);
    HAL_UART_Receive_IT(&huart1, &chr, 1);
  }
}
/* USER CODE END Application */

