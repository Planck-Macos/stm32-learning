#ifndef __MUTEX_TASK_H__
#define __MUTEX_TASK_H__

#include "stm32f1xx_hal.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include <stdio.h>
#include "semphr.h"

void Queue_Send1(void *arg);
void Queue_Send2(void *arg);
void QueueMutex_Receive(void *arg);
void Mutex_Creat(void);


#endif
