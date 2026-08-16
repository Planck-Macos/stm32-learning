#include "dht11.h"



void DHT11_SetOutput(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  
  GPIO_InitStruct.Pin = GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);


}

void DHT11_SetInput(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  
  GPIO_InitStruct.Pin = GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

}


void DHT11_Start(void)
{
  DHT11_SetOutput();
  
  HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_RESET);
  
  delay_ms(20);

}


uint8_t DHT11_Check_Ack(void)
{
  uint8_t time = 0;
  DHT11_SetInput();
  
  while(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9) == GPIO_PIN_SET && time < 100)
  {
    
    time++;
    delay_us(1);
  }
  
  if(time >= 100)
  {
    return 1;
  }
  
  time = 0;
  
  while(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9) == GPIO_PIN_RESET && time < 100)
  {
  
    time++;
    delay_us(1);
  }
  if(time >= 100)
  {
    return 1;
  }
  time = 0;
  
  
  while(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9) == GPIO_PIN_SET && time < 100)
  {
    
    time++;
    delay_us(1);
  }
  
  if(time >= 100)
  {
    return 1;
  }
  
  time = 0;
  
  
  return 0;

}



uint8_t DHT11_Read_Bit(void)
{
  uint8_t time = 0;
  uint8_t level;
  //等待低电平结束
  while(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9) == GPIO_PIN_RESET && time < 100)
  {
  
    time++;
    delay_us(1);
  }
  delay_us(35);
  
  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9) == GPIO_PIN_SET)
  {
      level = 1;
  
  }
  else
  {
     level = 0;
  }
  
  //等待高电平结束
  time = 0;
  while(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9) == GPIO_PIN_SET && time < 100)
  {
    
    time++;
    delay_us(1);
  }
  

  
  return level;
  
  
}

//1011  1111

uint8_t DHT11_Read_Byte(void)
{
  uint8_t Byte_data = 0;
  uint8_t i;
  
  for(i = 0;i<8;i++) // 1 ->  10 -> 101 ->1011    
  {
    Byte_data =Byte_data << 1;
    Byte_data |= DHT11_Read_Bit();
  }
  
  return Byte_data;
}




float humidity,temperature;
void DHT11_Read(void)
{
  uint8_t humi_h,humi_l,temp_h,temp_l,crc,make_crc;
  
  DHT11_Start();
  if(DHT11_Check_Ack() == 0)
  {
    humi_h = DHT11_Read_Byte();
    humi_l = DHT11_Read_Byte();
    temp_h = DHT11_Read_Byte();
    temp_l = DHT11_Read_Byte();
    crc = DHT11_Read_Byte();
    
  }
  
  make_crc = humi_h + humi_l + temp_h + temp_l;
  
  if(make_crc == crc)
  {
    humidity = humi_h + (humi_l/10.0);
    temperature = temp_h + (temp_l/10.0);
    
    printf("湿度：%.1f %%RH,温度：%.1f ℃\r\n",humidity,temperature);
  }
  else
  {
    printf("校验位有错误\r\n");
  }
  

}