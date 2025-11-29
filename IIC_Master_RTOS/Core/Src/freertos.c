/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "OLED.h"
#include "mpu6050.h"
#include <stdio.h>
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
int id,acc_x,acc_y,acc_z,temp,gy_x,gy_y,gy_z;
/* USER CODE END Variables */
/* Definitions for Task1Handle */
osThreadId_t Task1HandleHandle;
const osThreadAttr_t Task1Handle_attributes = {
  .name = "Task1Handle",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Task2Handle */
osThreadId_t Task2HandleHandle;
const osThreadAttr_t Task2Handle_attributes = {
  .name = "Task2Handle",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for IICMutex1 */
osMutexId_t IICMutex1Handle;
const osMutexAttr_t IICMutex1_attributes = {
  .name = "IICMutex1"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void Task1(void *argument);
void Task02(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of IICMutex1 */
  IICMutex1Handle = osMutexNew(&IICMutex1_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of Task1Handle */
  Task1HandleHandle = osThreadNew(Task1, NULL, &Task1Handle_attributes);

  /* creation of Task2Handle */
  Task2HandleHandle = osThreadNew(Task02, NULL, &Task2Handle_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_Task1 */
/**
  * @brief  Function implementing the Task1Handle thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_Task1 */
void Task1(void *argument)
{
  /* USER CODE BEGIN Task1 */

  // 在任务开始时进行初始化，确保在RTOS调度器启动后进行
  // 先等待MPU6050初始化完成（Task2优先级更高，会先执行）
  osDelay(200);  // 等待系统稳定和MPU6050初始化完成
  OLED_Init();

  /* Infinite loop */
  for(;;)
  {
	  if(osMutexAcquire(IICMutex1Handle, 500) == osOK)  // 增加超时时间到500ms
	  {
		  // 使用不同的坐标显示数据，避免覆盖
		  OLED_ShowNum(0,0,acc_x,5,OLED_8X16);     // 第一行显示X轴加速度
		  OLED_ShowNum(0,2,acc_y,5,OLED_8X16);     // 第三行显示Y轴加速度
		  OLED_Update();
		  osMutexRelease(IICMutex1Handle);
	   }
	  osDelay(500);
   }
  /* USER CODE END Task1 */
}

/* USER CODE BEGIN Header_Task02 */
/**
* @brief Function implementing the Task2Handle thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Task02 */
void Task02(void *argument)
{
  /* USER CODE BEGIN Task02 */
  // 在任务开始时进行MPU6050初始化，确保在RTOS调度器启动后进行
  osDelay(100);  // 等待系统稳定
  MPU6050_Init();

  // 额外延时确保初始化完成
  osDelay(200);

  /* Infinite loop */
  for(;;)
  {
		if(osMutexAcquire(IICMutex1Handle, 500) == osOK)  // 增加超时时间到500ms
		{
			id = MPU6050_Read(MPU6050_WHO_AM_I);
			acc_x=MPU6050_acc_x();
			acc_y=MPU6050_acc_y();
			acc_z=MPU6050_acc_z();
			temp=MPU6050_temp();
			gy_x=MPU6050_gy_x();
			gy_y=MPU6050_gy_y();
			gy_z=MPU6050_gy_z();
			printf("ID=%d;Xa:%d,Ya:%d,Za:%d,t:%d,Xj:%d,Yj:%d,Zj:%d\r\n",id,acc_x,acc_y,acc_z,temp,gy_x,gy_y,gy_z);
			osMutexRelease(IICMutex1Handle);
		}
		osDelay(500);
  }
  /* USER CODE END Task02 */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

