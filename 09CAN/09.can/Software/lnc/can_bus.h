#ifndef __CAN_BUS_H__
#define __CAN_BUS_H__

#include "stm32f1xx_hal.h"
#include "can.h"
#include <stdio.h>

/*
 * CAN总线初始化函数：
 * - 配置CAN滤波器
 * - 启用接收中断
 * - 启动CAN外设
 */
void CAN_Init(void);

/*
 * 发送CAN报文函数：
 * id：报文ID
 * id_flag：0表示标准帧，1表示扩展帧
 * dat：指向要发送的数据，最多8字节
 */
void CAN_Send(uint32_t id, uint8_t id_flag, uint8_t *dat);

/*
 * CAN测试函数，进入后会不断发送固定测试报文，
 * 适用于验证CAN发送功能是否正常
 */
void CAN_Test(void);

#endif /* __CAN_BUS_H__ */

