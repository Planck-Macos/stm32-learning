// #include "event_group_task.h"

/*
	EventBits_t xEventGroupWaitBits(EventGroupHandle_t xEventGroup,
                                const EventBits_t uxBitsToWaitFor,
                                const BaseType_t xClearOnExit,
                                const BaseType_t xWaitForAllBits,
                                TickType_t xTicksToWait);
	参数说明：
		1.xEventGroup：需要处理的事件组句柄
		1.uxBitsToWaitFor：要等待的位掩码，如 0x03 表示等待 bit0 和 bit1。
		2.xClearOnExit：如果为 pdTRUE，成功等待后自动清除这些位；为 pdFALSE 则保留。
		3.xWaitForAllBits：如果为 pdTRUE，表示所有位都置 1 才返回；为 pdFALSE 表示任意一位置 1 就返回。
		4.xTicksToWait：超时时间，单位为系统节拍，portMAX_DELAY 表示永久等待。
	返回值：当前事件组的值（可能在清除前返回，具体看实现）。
*/


 //任务执行流程：Task1(3s) → Task2(6s) → Task3(9s)，只执行一遍
// EventGroupHandle_t eventHandle = NULL;

// #define TASK1_BIT (1 << 0)
// #define TASK2_BIT (1 << 1)
// #define TASK3_BIT (1 << 2)

// #define ALL_BIT (TASK1_BIT | TASK2_BIT | TASK3_BIT)
// #define TASK12 (TASK1_BIT | TASK2_BIT)

// void Task1(void *arg)
// {
//     uint8_t count = 0;
//     while(count < 3)
//     {
//         printf("Task1:%d\r\n",count);//模拟事件的内容
//         count++;
//         vTaskDelay(pdMS_TO_TICKS(1000));//延时1s
//     }

//     printf("Task1已经运行了3s，等待事件组\r\n");
//     xEventGroupSetBits(eventHandle, TASK1_BIT);

//     //等待事件组中所有的位都被置位再退出
//     xEventGroupWaitBits(eventHandle, ALL_BIT, pdTRUE, pdTRUE, portMAX_DELAY);
//     vTaskDelete(NULL);
// } 

// void Task2(void *arg)
// {
//     uint8_t count = 0;
//     while(count < 6)
//     {
//         printf("Task2:%d\r\n",count);//模拟事件的内容
//         count++;
//         vTaskDelay(pdMS_TO_TICKS(1000));//延时1s
//     }

//     printf("Task2已经运行了6s，等待事件组\r\n");
//     xEventGroupSetBits(eventHandle, TASK2_BIT);
//     //等待事件组中所有的位都被置位再退出
//     xEventGroupWaitBits(eventHandle, ALL_BIT, pdTRUE, pdTRUE, portMAX_DELAY);
//     vTaskDelete(NULL);
// }

// void Task3(void *arg)
// {
//     //等待事件组中TASK1和TASK2位都被置位再继续执行
//     xEventGroupWaitBits(eventHandle, TASK12, pdFALSE, pdTRUE, portMAX_DELAY);
//     uint8_t count = 0;
//     while(count < 9)
//     {
//         printf("Task3:%d\r\n",count);//模拟事件的内容
//         count++;
//         vTaskDelay(pdMS_TO_TICKS(1000));//延时1s
//     }

//     printf("Task3已经运行了9s，等待事件组\r\n");
//     xEventGroupSetBits(eventHandle, TASK3_BIT);
//     //等待事件组中所有的位都被置位再退出
//     xEventGroupWaitBits(eventHandle, ALL_BIT, pdTRUE, pdTRUE, portMAX_DELAY);
//     vTaskDelete(NULL);
// }

// void Event_Group_Creat(void)
// {
//     eventHandle = xEventGroupCreate();
//     if(eventHandle == NULL)
//     {
//         printf("Event group creation failed!\n");
//         return;
//     }
//     xTaskCreate(Task1, "task1", 128, NULL, 3, NULL);
//     xTaskCreate(Task2, "task2", 128, NULL, 3, NULL);
//     xTaskCreate(Task3, "task3", 128, NULL, 3, NULL);
// }

//===============================================================================

//任务执行流程：Task1(3s) → Task2(6s) → Task3(9s) → Task1(3s)
#include "event_group_task.h"

EventGroupHandle_t eventHandle = NULL;

// 事件组位定义
#define TASK1_BIT     (1 << 0)
#define TASK2_BIT     (1 << 1)
#define ALL_DONE_BIT  (1 << 2)  // 一轮完整执行完毕，重启循环
#define WAIT_T1_T2    (TASK1_BIT | TASK2_BIT)

void Task1(void *arg)
{
    while(1)  // 永久循环，一轮结束自动重启
    {
        uint8_t count = 0;
        printf("\n===== 新一轮开始：Task1运行3s =====\r\n");
        while(count < 3)
        {
            printf("Task1:%d\r\n", count);
            count++;
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
        printf("Task1运行3s完成，置位TASK1_BIT，等待TASK2、TASK3执行完毕\r\n");
        xEventGroupSetBits(eventHandle, TASK1_BIT);

        // 阻塞等待整轮全部跑完的信号
        xEventGroupWaitBits(
            eventHandle,
            ALL_DONE_BIT,
            pdTRUE,    // pdTRUE：等待到后自动清除ALL_DONE_BIT
            pdTRUE,    // pdTRUE：必须等待所有指定位
            portMAX_DELAY
        );
        // 清空本轮任务标记，准备下一轮
        xEventGroupClearBits(eventHandle, WAIT_T1_T2);
    }
}

void Task2(void *arg)
{
    while(1)
    {
        // 先等Task1执行完成才能运行
        xEventGroupWaitBits(
            eventHandle,
            TASK1_BIT,
            pdFALSE,
            pdTRUE,
            portMAX_DELAY
        );

        uint8_t count = 0;
        printf("\n===== Task2开始运行6s =====\r\n");
        while(count < 6)
        {
            printf("Task2:%d\r\n", count);
            count++;
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
        printf("Task2运行6s完成，置位TASK2_BIT，等待TASK3执行完毕\r\n");
        xEventGroupSetBits(eventHandle, TASK2_BIT);

        // 等待整轮结束信号
        xEventGroupWaitBits(eventHandle, ALL_DONE_BIT, pdTRUE, pdTRUE, portMAX_DELAY);
    }
}

void Task3(void *arg)
{
    while(1)
    {
        // 必须等Task1、Task2全部完成才运行
        xEventGroupWaitBits(
            eventHandle,
            WAIT_T1_T2,
            pdFALSE,
            pdTRUE,
            portMAX_DELAY
        );

        uint8_t count = 0;
        printf("\n===== Task3开始运行9s =====\r\n");
        while(count < 9)
        {
            printf("Task3:%d\r\n", count);
            count++;
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
        printf("Task3运行9s完成，本轮全部结束，发送重启信号ALL_DONE_BIT\r\n");
        // 发送一轮结束标记，通知T1、T2重启下一轮
        xEventGroupSetBits(eventHandle, ALL_DONE_BIT);
    }
}

void Event_Group_Creat(void)
{
    eventHandle = xEventGroupCreate();
    if(eventHandle == NULL)
    {
        printf("Event group creation failed!\n");
        return;
    }
    // 创建三个常驻任务，不会删除，永久循环
    xTaskCreate(Task1, "task1", 128, NULL, 3, NULL);
    xTaskCreate(Task2, "task2", 128, NULL, 3, NULL);
    xTaskCreate(Task3, "task3", 128, NULL, 3, NULL);
}
