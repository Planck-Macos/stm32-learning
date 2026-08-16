#include "delay.h"

// 全局延时完成标志
static uint8_t TIM5_Delay_Finish = 0;



void delay_us(uint32_t us)  //现在还是会阻塞CPU  尝试中断实现
{
	__HAL_TIM_SET_COUNTER(&htim5,0);
	HAL_TIM_Base_Start(&htim5);
	while(__HAL_TIM_GET_COUNTER(&htim5) < us);
	HAL_TIM_Base_Stop(&htim5);
}


void delay_ms(uint32_t ms)
{
	while(ms > 0)
	{
		if(ms >= 65)
		{
			delay_us(65535);
			ms -= 65;
		}
		else
		{
			delay_us(1000 * ms);
			ms = 0;
		}
	}
	
}


void delay_us_it(uint32_t us)
{
  // 设置延时时间
  __HAL_TIM_SET_AUTORELOAD(&htim5, us - 1);  
  __HAL_TIM_SET_COUNTER(&htim5, 0);         // 清零计数器
  TIM5_Delay_Finish = 0;                    // 清除完成标志
  
  HAL_TIM_Base_Start_IT(&htim5);  // 启动定时器中断
}


void delay_ms_it(uint32_t ms)
{
  delay_us_it(ms * 1000);
}

//======================================================
// 查询延时是否完成
//======================================================
uint8_t delay_is_finish(void)
{
  return TIM5_Delay_Finish;
}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if(htim->Instance == TIM5)
  {
    HAL_TIM_Base_Stop_IT(&htim5);  // 关闭定时器中断
    TIM5_Delay_Finish = 1;         // 标记延时完成
  }
}

