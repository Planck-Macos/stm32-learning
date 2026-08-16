#include "LED_Task.h"

void LED1_Task(void *arg)
{
    while(1)
    {
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_SET);
        // HAL_Delay(200);
        vTaskDelay(pdMS_TO_TICKS(200)); // FreeRTOS 延时，与hal库的不同，不会阻塞主程序，不妨碍其他任务的执行
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_RESET);
        // HAL_Delay(200);
        vTaskDelay(pdMS_TO_TICKS(200)); // 
    }

}

void LED2_Task(void *arg)
{

    TickType_t xLastWakeTime;
    xLastWakeTime = xTaskGetTickCount(); // 获取当前的系统时间，单位为tick
    while(1)
    {
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_SET);
        // HAL_Delay(1000);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(1000)); // 与 vTaskDelay()不同，这个是，适合周期性任务
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_RESET);
        // HAL_Delay(1000);
        vTaskDelayUntil(&xLastWakeTime,pdMS_TO_TICKS(1000));//地址传递不需要重新赋值
    }

}

