#ifndef __LOOP_BUFFER_H__     
#define __LOOP_BUFFER_H__

#include "stm32f1xx_hal.h"

#define MAX_SIZE 128   //数组的大小
#define MAX_NODE_NUM 10   //环形缓冲区大小


//结点结构体
typedef struct
{
  uint8_t data[MAX_SIZE];   //存放数据的数组
  uint8_t len;       //数据长度
}node_t;   


//环形缓冲区结构体
typedef struct
{
  node_t node[MAX_NODE_NUM];   //结点
  uint8_t write_index;   //写索引
  uint8_t read_index;    //读索引
}loop_buffer_t;

extern loop_buffer_t uart_loop_buffer;   //声明环形缓冲区方便外部函数使用


void loop_buffer_init(loop_buffer_t *buffer);
int loop_buffer_write(loop_buffer_t *buffer,node_t *dat);
int loop_buffer_read(loop_buffer_t *buffer,node_t *readdat);

#endif

