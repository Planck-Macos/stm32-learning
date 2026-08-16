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
#include <stdio.h>
#include "LED_Task.h"
#include "queue_task.h"
#include "mutex_task.h"
#include "semphr_task.h"
#include "event_group_task.h"
#include "notify_task.h"
#include "timer_task.h"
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
  TaskHandle_t LED1TaskHandle_t;//创建句柄，类似于huart1
  TaskHandle_t LED2TaskHandle_t;//创建句柄，类似于huart1
/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

//  BaseType_t ret1=0;
//  BaseType_t ret2=0;
//  eTaskState state;

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */

//	Semphr_Creat();//创建信号量任务
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  
  Timer_Create();//创建定时器任务
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  //  Queue_Creat();//创建队列任务
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  //创建任务
//	ret1 = xTaskCreate(LED1_Task, 			//任务的入口函数，指向需要执行的任务
//                    "led1_task", 		//任务的名字
//                    128, 				//栈的大小  计算方法为：项数*每一项所占的字节数
//                    NULL, 				//任务的形参
//                    3, 					//优先级  数字越大，优先程度越高
//                    &LED1TaskHandle_t);	//任务句柄指针
//	//任务状态测试 含义见eTaskState_t 枚举类型
//  state = eTaskGetState(LED1TaskHandle_t); //获取任务状态
//  printf("LED1_Task state is %d\r\n",state); //打印任务状态
  
//  vTaskSuspend(LED1TaskHandle_t); //挂起任务
//  state = eTaskGetState(LED1TaskHandle_t); //获取任务状态
//  printf("LED1_Task state is %d\r\n",state); //打印任务状态
//  
//  vTaskResume(LED1TaskHandle_t); //恢复任务
//  vTaskDelete(LED1TaskHandle_t); //删除任务
//  state = eTaskGetState(LED1TaskHandle_t); //获取任务状态
//  printf("LED1_Task state is %d\r\n",state); //打印任务状态

//	if(ret1 == pdPASS)
//	{
//		printf("LED1_Task is created successfully!\r\n");
//	}

//  ret2 = xTaskCreate(LED2_Task, 			//任务的入口函数，指向需要执行的任务
//                    "led2_task", 		//任务的名字
//                    128, 				//栈的大小  计算方法为：项数*每一项所占的字节数
//                    NULL, 				//任务的形参
//                    2, 					//优先级  数字越大，优先程度越高
//                    &LED2TaskHandle_t);	//任务句柄指针
//  
//  if(ret2 == pdPASS)
//  {
//    printf("LED2_Task is created successfully!\r\n");
//  }
//  

//  Notify_Creat();//创建任务通知任务
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */

//  Event_Group_Creat();//创建事件组
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void vApplicationMallocFailedHook(void)
{
	printf("malloc is failed!\r\n");
}
/* USER CODE END Application */

