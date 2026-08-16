#ifndef __SMG_H__
#define __SMG_H__

#include "stm32f1xx_hal.h"
#include "main.h"
#include "delay.h"


#define SMG_A0(x)  HAL_GPIO_WritePin(SMG_A0_GPIO_Port,SMG_A0_Pin,(x)? GPIO_PIN_SET:GPIO_PIN_RESET)
#define SMG_A1(x)  HAL_GPIO_WritePin(SMG_A1_GPIO_Port,SMG_A1_Pin,(x)? GPIO_PIN_SET:GPIO_PIN_RESET)
#define SMG_A2(x)  HAL_GPIO_WritePin(SMG_A2_GPIO_Port,SMG_A2_Pin,(x)? GPIO_PIN_SET:GPIO_PIN_RESET)

#define SMG_DATA(x)  HAL_GPIO_WritePin(SMG_DATA_GPIO_Port,SMG_DATA_Pin,(x)? GPIO_PIN_SET:GPIO_PIN_RESET)
#define SMG_LCLK(x)  HAL_GPIO_WritePin(SMG_LCLK_GPIO_Port,SMG_LCLK_Pin,(x)? GPIO_PIN_SET:GPIO_PIN_RESET)
#define SMG_SCLK(x)  HAL_GPIO_WritePin(SMG_SCLK_GPIO_Port,SMG_SCLK_Pin,(x)? GPIO_PIN_SET:GPIO_PIN_RESET)



void SMG_Show_Temp(void);
void smg_show_num(uint16_t num);



#endif 


