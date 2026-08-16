#ifndef __LED_TASK_H__
#define __LED_TASK_H__

#include "stm32f1xx_hal.h"
#include "FreeRTOS.h"
#include "task.h"

void LED1_Task(void *arg);
void LED2_Task(void *arg);

#endif
