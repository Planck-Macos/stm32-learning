#ifndef __DELAY_H__
#define __DELAY_H__

#include "stm32f1xx_hal.h"
#include "tim.h"

void delay_us(uint32_t us);
void delay_ms(uint32_t ms);

void delay_us_it(uint32_t us);
void delay_ms_it(uint32_t ms);

#endif


