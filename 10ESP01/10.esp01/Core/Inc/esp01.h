#ifndef __ESP01_H__
#define __ESP01_H__

#include "stm32f1xx_hal.h"
#include <stdio.h>
#include <string.h>
#include "usart.h"

void ESP01_Clear(void);
int ESP01_Send_cmd(char *cmd,char *res,uint16_t timeout);
int ESP01_Recv_Char(uint8_t dat);
int ESP01_Send_Dat(uint8_t *dat,uint16_t len);
void ESP01_Test(void);

#endif
