#include "semphr_task.h"


///* ====================== 计数信号量演示：生产者释放、消费者阻塞获取 ====================== */
//// 定义计数信号量句柄，用于管理信号量实例
//SemaphoreHandle_t semSemaphoreHandle_t;

///**
// * @brief 信号量生产者任务：每隔1s释放1个计数信号量
// * @param arg 任务传入参数，本示例未使用
// * @retval 无
// */
//void Semphr_Give(void *arg)
//{
//    while(1) // FreeRTOS任务必须永久循环，不能return
//    {
//        // 释放1个计数信号量，信号量计数+1
//        xSemaphoreGive(semSemaphoreHandle_t);
//        // 延时1000ms，模拟每隔1秒产生1个“资源/消息”
//        vTaskDelay(pdMS_TO_TICKS(1000));
//    }
//}

///**
// * @brief 信号量消费者任务：阻塞等待获取信号量，获取后打印当前剩余计数
// * @param arg 任务传入参数，本示例未使用
// * @retval 无
// */
//void Semphr_Take(void *arg)
//{
//    BaseType_t count; // 存储当前信号量剩余可用数量
//    while(1)
//    {
//        /*
//         * 获取计数信号量
//         * 参数2：portMAX_DELAY 代表永久阻塞，直到拿到信号量才往下执行
//         * 信号量计数>0时直接获取，计数-1；计数=0时任务挂起阻塞
//         */
//        xSemaphoreTake(semSemaphoreHandle_t,portMAX_DELAY);
//        // 查询当前信号量剩余可用资源数量
//        count = uxSemaphoreGetCount(semSemaphoreHandle_t);
//        // 打印消费完成后，信号量还剩多少可用计数
//        printf("消费之后的信号量：%ld\r\n",count);
//    }
//}

///**
// * @brief 计数信号量初始化函数：创建信号量 + 创建生产者、消费者任务
// * @param 无
// * @retval 无
// */
//void Semphr_Creat(void)
//{
//    /*
//     * 创建计数信号量API：xSemaphoreCreateCounting(最大计数值, 初始计数值)
//     * 参数1：5 → 信号量最大缓存容量，最多同时存在5个可用信号量
//     * 参数2：0 → 初始可用数量为0，启动时无资源，消费者任务一开始会阻塞
//     * 返回值：信号量句柄，创建失败返回NULL（堆内存不足）
//     */
//    semSemaphoreHandle_t = xSemaphoreCreateCounting(5, 0);
//    if(semSemaphoreHandle_t == NULL)
//    {
//        // 创建失败，一般是FreeRTOS堆空间不够分配信号量控制块
//        printf("Semphr creation failed!\n");
//    }
//    else
//    {
//        printf("Semphr created successfully!\n");
//    }

//    // 创建生产者任务：任务函数、任务名、栈大小、参数、任务优先级、任务句柄(不保存填NULL)
//    xTaskCreate(Semphr_Give, "Semphr_Give", 128, NULL, 3, NULL);
//    // 创建消费者任务，优先级2，低于生产者，保证生产者优先运行释放信号量
//    xTaskCreate(Semphr_Take, "Semphr_Take", 128, NULL, 2, NULL);
//}



//二值信号量

/* ====================== 环形接力信号量：task1→task2→task3→task1 循环执行 ====================== */
// 三个独立计数信号量句柄，分别控制3个任务的运行许可
SemaphoreHandle_t sem1SemaphoreHandle_t;
SemaphoreHandle_t sem2SemaphoreHandle_t;
SemaphoreHandle_t sem3SemaphoreHandle_t;

/**
 * @brief 任务1：获取sem1许可 → 执行打印 → 释放sem2，唤醒任务2
 * @param arg 任务参数，未使用
 */
void Semphr_task1(void *arg)
{
    int num_give = 0; // 记录本任务执行次数
    while(1)
    {
        // 永久阻塞等待sem1信号量，没有信号量就挂起，不占用CPU
        xSemaphoreTake(sem1SemaphoreHandle_t,portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(100)); // 模拟业务耗时100ms
        printf("task1 give sem1SemaphoreHandle_t%d\r\n",num_give++);
        
        // 执行完毕，释放sem2，唤醒阻塞在sem2的task2
        xSemaphoreGive(sem2SemaphoreHandle_t);
    }
}

/**
 * @brief 任务2：获取sem2许可 → 执行打印 → 释放sem3，唤醒任务3
 * @param arg 任务参数，未使用
 */
void Semphr_task2(void *arg)
{
    int num_give = 0;
    while(1)
    {
        xSemaphoreTake(sem2SemaphoreHandle_t,portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(100));
        printf("task1 give semx2SemaphoreHandle_t%d\r\n",num_give++);
        
        // 释放sem3，触发task3运行
        xSemaphoreGive(sem3SemaphoreHandle_t);
    }
}

/**
 * @brief 任务3：获取sem3许可 → 执行打印 → 释放sem1，重新唤醒任务1，形成闭环
 * @param arg 任务参数，未使用
 */
void Semphr_task3(void *arg)
{
    int num_give = 0;
    while(1)
    {
        xSemaphoreTake(sem3SemaphoreHandle_t,portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(100));
        printf("task1 give semx3SemaphoreHandle_t%d\r\n",num_give++);
        
        // 释放sem1，闭环，下一轮从task1重新开始
        xSemaphoreGive(sem1SemaphoreHandle_t);
    }
}

/**
 * @brief 环形接力信号量初始化：创建3组计数信号量 + 创建3个流转任务
 * @param 无
 */
void Semphr_Creat(void)
{
    // 创建三组计数信号量，最大容量5，初始可用0
    sem1SemaphoreHandle_t = xSemaphoreCreateCounting(5, 0);
    sem2SemaphoreHandle_t = xSemaphoreCreateCounting(5, 0);
    sem3SemaphoreHandle_t = xSemaphoreCreateCounting(5, 0);
	
    // 手动释放1次sem1，给闭环一个启动信号，否则三个任务全部阻塞无法启动
	xSemaphoreGive(sem1SemaphoreHandle_t);
	
    // 创建3个任务，优先级全部为3，同优先级任务按时间片轮转
    xTaskCreate(Semphr_task1, "Semphr_Task1", 128, NULL, 3, NULL);
	xTaskCreate(Semphr_task2, "Semphr_Task2", 128, NULL, 3, NULL);
	xTaskCreate(Semphr_task3, "Semphr_Task3", 128, NULL, 3, NULL);
}

