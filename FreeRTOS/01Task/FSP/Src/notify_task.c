#include "notify_task.h"

//模拟信号量

// TaskHandle_t task1Handle_t;
// TaskHandle_t task2Handle_t;
// TaskHandle_t task3Handle_t;

// void task1(void *arg)
// {
//     int num_give = 0;
//     while(1)
//     {
//         ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
//         vTaskDelay(pdMS_TO_TICKS(100));
//         printf("task1 give %d\r\n",num_give++);
        
//         xTaskNotifyGive(task2Handle_t);
//     }
// }
// void task2(void *arg)
// {
//     int num_give = 0;
//     while(1)
//     {
//         ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
//         vTaskDelay(pdMS_TO_TICKS(100));
//         printf("task2 give %d\r\n",num_give++);
        
//         xTaskNotifyGive(task3Handle_t);
//     }
// }
// void task3(void *arg)
// {
//     int num_give = 0;
//     while(1)
//     {
//         ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
//         vTaskDelay(pdMS_TO_TICKS(100));
//         printf("task3 give %d\r\n",num_give++);
        
//         xTaskNotifyGive(task1Handle_t);
//     }
// }

// void Notify_Creat(void)
// {
//     xTaskCreate(task1, "Semphr_Task1", 128, NULL, 3, &task1Handle_t);
// 	xTaskCreate(task2, "Semphr_Task2", 128, NULL, 3, &task2Handle_t);
// 	xTaskCreate(task3, "Semphr_Task3", 128, NULL, 3, &task3Handle_t);

//     xTaskNotifyGive(task1Handle_t);  // 手动释放一次task1，给闭环一个启动信号，否则三个任务全部阻塞无法启动
// }

//模拟事件组
TaskHandle_t task1Handle_t;
TaskHandle_t task2Handle_t;
TaskHandle_t task3Handle_t;

#define TASK1_BIT 0x01  // 二进制 001：代表任务1完成信号
#define TASK2_BIT 0x02  // 二进制 010：代表任务2完成信号
#define TASK3_BIT 0x04  // 二进制 100：代表任务3完成信号

#define ALL_BIT (TASK1_BIT | TASK2_BIT | TASK3_BIT)  // 二进制 111：代表所有任务完成信号

void task1(void *arg)
{
    uint32_t count = 0;
    uint32_t recv_value = 0;
    uint32_t notify_value = 0;
    while(count < 3)
    {
        printf("task1:%d\r\n",count);
        count++;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    printf("task1已经运行了3s，等待事件组\r\n");
    xTaskNotify(task2Handle_t, TASK1_BIT, eSetBits);  // 通知任务2，任务1已完成
    xTaskNotify(task3Handle_t, TASK1_BIT, eSetBits);  // 通知任务3，任务1已完成

    while((recv_value & (TASK2_BIT | TASK3_BIT) )!= (TASK2_BIT | TASK3_BIT))  // 等待所有任务完成信号
    {
        xTaskNotifyWait(0x00, 0x00, &recv_value, portMAX_DELAY);  // 等待任务2和任务3的完成信号
        recv_value |= notify_value;  // 将接收到的完成信号累加到recv_value中
    }
    printf("task1收到任务2和任务3的完成信号，继续执行\r\n");
    vTaskDelete(NULL);
}

void task2(void *arg)
{
    uint32_t count = 0;
    uint32_t recv_value = 0;
    uint32_t notify_value = 0;
    while(count < 6)
    {
        printf("task2:%d\r\n",count);
        count++;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    printf("task2已经运行了3s，等待事件组\r\n");
    xTaskNotify(task1Handle_t, TASK2_BIT, eSetBits);  // 通知任务1，任务2已完成
    xTaskNotify(task3Handle_t, TASK2_BIT, eSetBits);  // 通知任务3，任务2已完成

    while((recv_value & (TASK1_BIT | TASK3_BIT) )!= (TASK1_BIT | TASK3_BIT))  // 等待所有任务完成信号
    {
        xTaskNotifyWait(0x00, 0x00, &recv_value, portMAX_DELAY);  // 等待任务2和任务3的完成信号
        recv_value |= notify_value;  // 将接收到的完成信号累加到recv_value中
    }
    printf("task2收到任务1和任务3的完成信号，继续执行\r\n");
    vTaskDelete(NULL);
}

void task3(void *arg)
{
    uint32_t count = 0;
    uint32_t recv_value = 0;
    uint32_t notify_value = 0;
    while(count < 9)
    {
        printf("task3:%d\r\n",count);
        count++;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    printf("task3已经运行了3s，等待事件组\r\n");
    xTaskNotify(task1Handle_t, TASK3_BIT, eSetBits);  // 通知任务1，任务3已完成
    xTaskNotify(task2Handle_t, TASK3_BIT, eSetBits);  // 通知任务2，任务3已完成

    while((recv_value & (TASK1_BIT | TASK2_BIT) )!= (TASK1_BIT | TASK2_BIT))  // 等待所有任务完成信号
    {
        xTaskNotifyWait(0x00, 0x00, &recv_value, portMAX_DELAY);  // 等待任务2和任务3的完成信号
        recv_value |= notify_value;  // 将接收到的完成信号累加到recv_value中
    }
    printf("task3收到任务1和任务2的完成信号，继续执行\r\n");
    vTaskDelete(NULL);
}

void Notify_Creat(void)
{
    xTaskCreate(task1, "task1", 128, NULL, 3, &task1Handle_t);
    xTaskCreate(task2, "task2", 128, NULL, 3, &task2Handle_t);
    xTaskCreate(task3, "task3", 128, NULL, 3, &task3Handle_t);
}
