#include "loop_buffer.h"
#include <string.h>   




//①初始化
void loop_buffer_init(loop_buffer_t *buffer)
{
  buffer->write_index = 0;
  buffer->read_index = 0;
  
  for(int i = 0; i < MAX_NODE_NUM; i++)
  {
    buffer->node[i].len = 0;
    for(int j = 0; j < MAX_SIZE; j++)
    {
        buffer->node[i].data[j] = 0;
    }
  }
}

//②写入
int loop_buffer_write(loop_buffer_t *buffer,node_t *dat)
{
  uint8_t next_index = (buffer->write_index + 1) % MAX_NODE_NUM;    //保存下一个结点的位置的数据
  if(next_index == buffer->read_index)  //判满
  {
    return -1;
  }
  
  memcpy(&buffer->node[buffer->write_index],dat,sizeof(node_t));
  
  buffer->write_index = next_index;
  
  return 0;
}

//③读出
int loop_buffer_read(loop_buffer_t *buffer,node_t *readdat)
{
	if(buffer->read_index == buffer->write_index )  //判空
  {
    return -1;
  }
	
	memcpy(readdat,&buffer->node[buffer->read_index],sizeof(node_t));
	
	buffer->read_index = (buffer->read_index + 1) % MAX_NODE_NUM; //更新读索引值
	
	return 0;
}




