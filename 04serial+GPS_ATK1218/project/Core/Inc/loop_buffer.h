#ifndef __LOOP_BUFFER_H__
#define __LOOP_BUFFER_H__

#include "stm32f1xx_hal.h"

#define MAX_SIZE (128)
typedef struct {
	uint8_t data[MAX_SIZE];
	uint16_t len;
} note_t;

#define MAX_NODE_NUM (10)

typedef struct {
	note_t note[MAX_NODE_NUM];
	uint8_t write_index;
	uint8_t read_index;
} loop_buffer_t;

// 声明全局缓冲区变量
extern loop_buffer_t bd_uart_loop_buffer;

// 函数声明
void loop_buffer_init(loop_buffer_t *buffer);
int write_data_to_loop_buffer(loop_buffer_t *buffer, note_t *dat);
int read_data_from_loop_buffer(loop_buffer_t *buffer, note_t *dat);

#endif /* __LOOP_BUFFER_H_*/

