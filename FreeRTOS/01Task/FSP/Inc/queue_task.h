#ifndef __QUEUE_TASK_H__
#define __QUEUE_TASK_H__

#include "stm32f1xx_hal.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include <stdio.h>
#include "semphr.h"

void Queue_Send(void *arg);
void Queue_Receive(void *arg);
void Queue_Creat(void);


#endif
