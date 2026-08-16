#include "queue_task.h"

QueueHandle_t numQueueHandle_t;

/* @brief   队列发送任务函数
 * @param   arg：任务创建时传入的自定义参数，本示例未使用，统一写void *arg作为标准格式
 * @retval  无，任务是死循环，不会主动退出
 * @note    任务优先级3，高于接收任务(优先级2)，CPU会优先调度本发送任务运行
*/
void Queue_Send(void *arg)
{
    BaseType_t ret = 0;  // 存储队列发送API的返回值，BaseType_t是FreeRTOS标准返回类型
    int num = 0;         // 待发送到队列的整型数据，每次循环自增
    
    // FreeRTOS任务标准死循环，任务一旦创建成功就持续循环执行，不能return
    while(1)
    {
        /* 函数原型：BaseType_t xQueueSend(QueueHandle_t xQueue, const void *pvItemToQueue, TickType_t xTicksToWait);
         * 参数1：numQueueHandle_t  目标队列句柄，指定往哪个队列发数据
         * 参数2：&num              待发送数据的内存地址，函数内部会拷贝sizeof(int)字节到队列存储区
         * 参数3：portMAX_DELAY     阻塞等待时长，portMAX_DELAY代表永久阻塞
         *         含义：如果队列已满，本任务立即进入阻塞态，让出CPU，直到队列出现空闲位置才恢复运行
         * 返回值：pdPASS(1)发送成功；pdFALSE(0)发送失败
		*/
        ret = xQueueSend(numQueueHandle_t, &num, portMAX_DELAY);

        // 判断发送结果
        if(ret == pdPASS)
        {
            printf("Send data: %d\r\n", num);
        }
        else
        {
            // 本示例使用portMAX_DELAY永久等待，理论上不会进入失败分支
            printf("Send data failed!\r\n");
        }

        num++;  // 发送完成后数值自增，下一次发送新数字
        
        /* vTaskDelay：相对延时函数，阻塞当前任务，释放CPU给其他就绪任务
         * pdMS_TO_TICKS(500)：毫秒转系统时钟节拍，此处延时500ms
         * 延时期间本任务变为阻塞态，低优先级接收任务可获得CPU执行权
         */
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

/* @brief   队列接收任务函数
 * @param   arg：任务创建传入参数，示例未使用
 * @retval  无，死循环常驻运行
 * @note    任务优先级2，低于发送任务，系统空闲时才会调度运行
*/
void Queue_Receive(void *arg)
{
    int num = 0;  // 缓冲区，存放从队列读出的数据
    
    while(1)
    {
        /* 函数原型：BaseType_t xQueueReceive(QueueHandle_t xQueue, void *pvBuffer, TickType_t xTicksToWait);
         * 参数1：numQueueHandle_t 队列句柄，指定从哪个队列读取数据
         * 参数2：&num 接收缓冲区地址，函数会把队列里的数据拷贝到该地址
         * 参数3：0 阻塞等待时间=0，代表非阻塞读取
         *         含义：如果队列为空，函数立刻返回pdFALSE，任务不阻塞、继续往下执行代码
         * 返回值：pdPASS读取成功；pdFALSE读取失败（队列为空）
        */
        BaseType_t ret = xQueueReceive(numQueueHandle_t, &num, 0);
        
        if(ret == pdPASS)
        {
            // 成功读到队列中的数据并打印
            printf("Received data: %d\r\n", num);
        }
        else
        {
            // 队列无数据，读取失败，打印提示
            printf("Receive data failed!\r\n");
        }

        // 接收任务阻塞1000ms，1秒读取一次队列
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

/* @brief   队列初始化创建函数，应用入口调用一次即可
 * @param   无
 * @retval  无
 * @note    1. 创建消息队列，队列深度5，每个消息存储1个int类型数据
 *          2. 创建发送、接收两个独立任务，配置栈大小、优先级
 *          3. 发送任务优先级更高，保证优先产生数据放入队列
*/
void Queue_Creat(void)
{
    /* 函数原型：QueueHandle_t xQueueCreate(UBaseType_t uxQueueLength, UBaseType_t uxItemSize);
     * 参数1：uxQueueLength=5 队列深度：该队列最多同时存放5条消息
     * 参数2：uxItemSize=sizeof(int) 单条消息占用字节数，此处每条存一个int整型
     * 返回值：非NULL=队列创建成功，返回队列句柄；NULL=内存不足，创建失败
    */
    numQueueHandle_t = xQueueCreate(5, sizeof(int));
    
    // 判断队列是否创建成功
    if(numQueueHandle_t == NULL)
    {
        printf("Queue creation failed!\n");
    }
    else
    {
        printf("Queue created successfully!\n");
    }

    /* xTaskCreate 任务创建函数原型：
     * BaseType_t xTaskCreate(TaskFunction_t pxTaskCode,
     *                         const char * const pcName,
     *                         const configSTACK_DEPTH_TYPE usStackDepth,
     *                         void * const pvParameters,
     *                         UBaseType_t uxPriority,
     *                         TaskHandle_t * const pxCreatedTask);
     * 参数1：Queue_Send     任务函数入口地址
     * 参数2："Queue_Send"   任务名称，调试时方便识别任务
     * 参数3：128            任务栈深度，单位word（4字节），此处栈大小128*4=512字节
     * 参数4：NULL           传给任务函数的参数，本示例无参数
     * 参数5：3              任务优先级，数字越大优先级越高
     * 参数6：NULL           不保存任务句柄，后续不需要操作该任务
	*/
    // 创建队列发送任务，优先级3高于接收任务，系统优先执行发送
    xTaskCreate(Queue_Send, "Queue_Send", 128, NULL, 3, NULL);
    
    // 创建队列接收任务，优先级2，优先级更低
    xTaskCreate(Queue_Receive, "Queue_Receive", 128, NULL, 2, NULL);
}

