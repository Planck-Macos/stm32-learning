//拓展任务：
/*
	实现队列和互斥信号量、二值信号量结合，使用了，一个队列，一个互斥信号量、两个二值信号量
	效果：send1 -> recv ->send2 ->recv -> send1 -> ...
	
	拆解逻辑：队列用于传输数据、写入数据、存储数据
			 互斥信号量用于锁死串口，因为就只用了一个串口，保证每个任务不会干扰目前运行的任务
			 二值信号量用于调整每个任务的状态，用来控制每个任务是否工作
*/

#include "mutex_task.h"

//全局变量句柄
QueueHandle_t numHandle_t;      //队列句柄，用于两个发送任务向队列写入int类型数据
SemaphoreHandle_t mutexHandle_t; //互斥信号量句柄，用来保护printf串口输出，防止多任务同时打印造成输出乱码
SemaphoreHandle_t sem1Handle_t;   //二值信号量1句柄，Queue_Send1发送完成后释放，通知接收任务来取数据
SemaphoreHandle_t sem2Handle_t;   //二值信号量2句柄，Queue_Send2发送完成后释放，通知接收任务来取数据

/**
 * @brief  队列发送任务1：每隔1s往队列写入数据num，写完释放二值信号量sem1通知接收任务
 * @param  arg 任务传入参数，本任务未使用
 * @retval 无
 * @note   任务优先级3，和另外两个任务同优先级，FreeRTOS时间片轮转调度
 */
void Queue_Send1(void *arg)
{
    BaseType_t ret = 0;     //保存队列操作返回值，pdPASS成功 / pdFALSE失败
    int num = 0;            //待发送的数据，每次循环自增
    while(1)
    {
        /* 将变量num的数据拷贝发送到队列，阻塞等待时间10个tick，队列满则等待10tick */
        ret = xQueueSend(numHandle_t, &num, pdMS_TO_TICKS(10)); 

        //获取互斥信号量，访问临界资源串口printf，portMAX_DELAY永久等待直到拿到信号量
        xSemaphoreTake(mutexHandle_t, portMAX_DELAY); 
        if(ret == pdPASS)
        {
            //队列发送成功，打印发送的数据
            printf("Send1 data: %d\r\n", num);
            xSemaphoreGive(sem1Handle_t); //释放二值信号量1，通知接收任务：任务1有数据已经入队
        }
        else
        {
            //队列发送失败，一般是队列满，等待超时没有空位
            printf("Send1 data failed!\r\n");
        }
        xSemaphoreGive(mutexHandle_t); //释放互斥信号量，其他任务可以使用串口打印

        num++;  //数据自增，下一轮发送新数值

        vTaskDelay(pdMS_TO_TICKS(1000));//任务延时1s，让出CPU，1s后该任务再次就绪
    }

}

/**
 * @brief  队列发送任务2：每隔1s往队列写入数据num，写完释放二值信号量sem2通知接收任务
 * @param  arg 任务传入参数，本任务未使用
 * @retval 无
 * @note   初始发送值是10，每次循环+1；优先级3，和其他任务时间片轮转
 */
void Queue_Send2(void *arg)
{
    BaseType_t ret = 0;     //队列API返回状态
    int num = 10;           //任务2的发送初始数据
    while(1)
    {
        //把num写入队列，最多等待10tick，队列满就超时返回
        ret = xQueueSend(numHandle_t, &num, pdMS_TO_TICKS(10));
        
        xSemaphoreTake(mutexHandle_t, portMAX_DELAY); //获取互斥锁，独占串口输出
        if(ret == pdPASS)
        {
            printf("Send2 data: %d\r\n", num);
            xSemaphoreGive(sem2Handle_t); //释放二值信号量2，通知接收任务2有数据入队
        }
        else
        {
            printf("Send2 data failed!\r\n");
        }
        xSemaphoreGive(mutexHandle_t); //释放串口互斥锁

        num++;  //发送数值自增

        vTaskDelay(pdMS_TO_TICKS(1000));//延时1s，周期性发送
    }

}

/**
 * @brief  队列接收任务：等待二值信号量sem1/sem2，收到信号后从队列读取数据并打印
 * @param  arg 任务传入参数，本任务未使用
 * @retval 无
 * @note   逻辑：先检测sem1信号量，有信号就读取队列；没有再检测sem2；都没有则延时1s再轮询
 *         xQueueReceive等待时间设置0：不阻塞，队列空直接返回失败
 */
void QueueMutex_Receive(void *arg)
{
    BaseType_t ret = 0;         //队列接收返回状态
    int recv_num = 0;           //存放从队列读到的数据
    BaseType_t sem_ret = 0;      //二值信号量take操作返回状态

    while(1)
    {
        /* 获取二值信号量1，等待最多10tick。
         * 二值信号量被Send1 Give之后才可以Take成功；超时没拿到返回pdFALSE */
        sem_ret = xSemaphoreTake(sem1Handle_t, pdMS_TO_TICKS(10)); 
        if(sem_ret == pdPASS)
        {
            //拿到sem1信号量，代表Send1任务已经放入数据，尝试读取队列，0代表不阻塞
            ret = xQueueReceive(numHandle_t,&recv_num,0);
            
            xSemaphoreTake(mutexHandle_t, portMAX_DELAY); //获取串口互斥锁
            if(ret == pdPASS)
            {
                printf("Receive1 data: %d\r\n", recv_num);
            }
            else
            {
                //信号量来了但是队列已经空，出现数据丢失
                printf("Receive1 data failed!\r\n");
            }
            xSemaphoreGive(mutexHandle_t); //释放串口互斥锁

            continue; //结束本次循环，回到while开头，继续检测信号量
        }

        /* 获取二值信号量2，等待最多10tick，等待Send2任务释放信号量 */
        sem_ret = xSemaphoreTake(sem2Handle_t, pdMS_TO_TICKS(10)); 
        if(sem_ret == pdPASS)
        {
            ret = xQueueReceive(numHandle_t,&recv_num,0); //读取队列，不阻塞
            xSemaphoreTake(mutexHandle_t, portMAX_DELAY); //上锁串口
            if(ret == pdPASS)
            {
                printf("Receive2 data: %d\r\n", recv_num);
            }
            else
            {
                printf("Receive2 data failed!\r\n");
            }
            xSemaphoreGive(mutexHandle_t); //解锁串口
            continue; //结束本次循环，回到while开头
        }

        //两个信号量都没有获取到，延时1s，降低CPU占用
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

/**
 * @brief  创建互斥信号量、二值信号量、消息队列、3个业务任务
 * @param  无
 * @retval 无
 * @note   注意：xSemaphoreCreateBinary创建的二值信号量初始状态是空，需要先Give才可以Take；
 *         互斥信号量创建完成默认是可用状态；
 *         三个任务优先级全部为3，FreeRTOS同优先级时间片轮转调度，执行顺序不确定；
 *         队列深度10，每个成员大小sizeof(int)
 */
void Mutex_Creat(void)
{
    //创建互斥信号量，互斥信号量创建后默认处于可用状态
    mutexHandle_t = xSemaphoreCreateMutex(); 
    if(mutexHandle_t == NULL)
    {
        //内存不足创建失败
        printf("Mutex creation failed!\r\n");
    }
    else
    {
        printf("Mutex created successfully!\r\n");
    }

    //创建二值信号量1，二值信号量创建后默认计数值为0（空）
    sem1Handle_t = xSemaphoreCreateBinary(); 
    if(sem1Handle_t == NULL)
    {
        printf("Binary semaphore1 creation failed!\r\n");
    }
    else
    {
        printf("Binary semaphore1 created successfully!\r\n");
    }

    //创建二值信号量2
    sem2Handle_t = xSemaphoreCreateBinary(); 
    if(sem2Handle_t == NULL)
    {
        printf("Binary semaphore2 creation failed!\r\n");
    }
    else
    {
        printf("Binary semaphore2 created successfully!\r\n");
    }

    //创建消息队列：队列长度10，每个队列项大小为int字节大小
    numHandle_t = xQueueCreate(10, sizeof(int)); 
    if(numHandle_t == NULL || mutexHandle_t == NULL)
    {
        //堆内存不足，队列创建失败
        printf("Queue creation failed!\r\n");
    }
    else
    {
        printf("Queue created successfully!\r\n");
    }

    /**
     * FreeRTOS任务创建
     * 参数1：任务函数入口
     * 参数2：任务名字，用于调试
     * 参数3：任务栈大小，单位word(4字节)，这里128代表512字节栈空间
     * 参数4：传入任务的参数，NULL无参数
     * 参数5：任务优先级，数字越大优先级越高，3
     * 参数6：任务句柄，NULL不需要保存句柄
     *
     * 三个任务优先级完全相同，FreeRTOS同优先级采用时间片轮转调度，三者会轮流跑，没有固定先后顺序。
     */
    xTaskCreate(Queue_Send1, "Queue_Send1", 128, NULL, 3, NULL);
    xTaskCreate(Queue_Send2, "Queue_Send2", 128, NULL, 3, NULL);
    xTaskCreate(QueueMutex_Receive, "Queue_Receive", 128, NULL, 3, NULL);

    printf("Tasks created successfully!\r\n");
}
