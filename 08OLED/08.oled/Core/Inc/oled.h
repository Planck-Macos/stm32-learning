#ifndef __OLED_H__
#define __OLED_H__

#include "stm32f1xx_hal.h"
#include "i2c.h"


void OLED_Test();

void OLED_Show_Char(uint8_t page,uint8_t col,uint8_t ch);
void OLED_Show_String(uint8_t page,uint8_t col,char* string);


#endif


