#include "timer_task.h"

//软件定时器句柄，FreeRTOS软件定时器由【定时器服务任务】后台调用回调函数
TimerHandle_t timer1Handle_t;

/**
 * @brief 软件定时器1的回调函数
 * @param xTimer 当前触发的定时器句柄
 * @note 注意：回调函数运行在FreeRTOS内置的定时器服务任务上下文，**不是你的应用任务**
 *       回调函数限制：不能调用会阻塞的API（vTaskDelay、xSemaphoreTake带阻塞时间等）；执行时间尽量短
 */
void timer1callback(TimerHandle_t xTimer)
{
	//判断触发回调的定时器是不是timer1Handle_t，多个定时器共用同一个回调函数时该判断才有意义
	if(xTimer == timer1Handle_t)
	{
		//翻转PC0引脚电平，实现LED闪烁
		HAL_GPIO_TogglePin(GPIOC,GPIO_PIN_0);
		
		printf("timer1 callback is succeed\r\n");
	}
}

/**
 * @brief 创建并启动FreeRTOS软件定时器
 */
void Timer_Create(void)
{
	/*
	xTimerCreate 参数：
	1. pcTimerName：定时器名字，调试用 "timer1"
	2. xTimerPeriodInTicks：定时器周期，500ms，转换成tick
	3. uxAutoReload：pdTRUE = 自动重载(周期定时器)；pdFALSE = 单次定时器，执行一次后停止
	4. pvTimerID：定时器ID，用户自定义参数，这里不用填NULL
	5. pxCallbackFunction：定时器到期执行的回调函数
	
	返回：TimerHandle_t；内存不足返回NULL
	*/
	timer1Handle_t = xTimerCreate("timer1",pdMS_TO_TICKS(500),pdTRUE,NULL,timer1callback);
	
	/*
	xTimerStart：开启定时器
	参数1：定时器句柄
	参数2：xTicksToWait：命令队列阻塞等待时间；0代表不阻塞。
	软件定时器的启停、修改周期等命令，是投递到定时器服务任务的命令队列。
	0：如果队列满，直接返回，不等待。
	*/
	xTimerStart(timer1Handle_t,0);
	
}
