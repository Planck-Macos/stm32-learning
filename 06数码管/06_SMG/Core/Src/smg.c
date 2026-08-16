#include "smg.h"

extern float humidity,temperature;


uint8_t SMG_DuanNum[] = {0xFC,0x60,0xDA,0xF2,0x66,
                         0xB6,0xBE,0xE0,0xFE,0xF6,
                         0xEE,0x3E,0x9C,0x7A,0x9E,
                         0x8E,0x01,0x00};

                         
                         
//位选函数：显示第几位传入参数即可pos：0-7                        
void SMG_Wei(uint8_t pos) // pos = 2 0000 0010 &  0000 0001  
{
  SMG_A0(pos & 0x01);  // pos = 2 0000 0010 &  0000 0001   = 0
  SMG_A1((pos>>1) & 0x01);   //1 pos = 2>>1  0000 0001 &  0000 0001   = 1
  SMG_A2((pos>>2) & 0x01);  // 0  pos = 2>>2 0000 0000 &  0000 0001   = 0
}

void SMG_Duan(uint8_t dat)
{
  for(int i = 0;i < 8;i++)  //1111 1100 
  {
    SMG_DATA((dat>>i) & 0x01);
    SMG_SCLK(1);  //上升沿输入   下降沿是否输入待验证？
    delay_us(1);
    SMG_SCLK(0);
    
  }
  
  SMG_LCLK(1);  //上升沿输入   下降沿是否输入待验证？
  delay_us(1);
  SMG_LCLK(0);

}
void SMG_Show(uint8_t wei,uint8_t duan)
{
  
  SMG_Duan(duan);
  
  
  SMG_Wei(wei);
  delay_ms(1);
  
 
  
}

void SMG_Show_Day()
{
  SMG_Show(0,SMG_DuanNum[2]);
  SMG_Show(1,SMG_DuanNum[0]);
  SMG_Show(2,SMG_DuanNum[2]);
  SMG_Show(3,SMG_DuanNum[5]);
  SMG_Show(4,SMG_DuanNum[1]);
  SMG_Show(5,SMG_DuanNum[2]);
  SMG_Show(6,SMG_DuanNum[1]);
  SMG_Show(7,SMG_DuanNum[4]);
}


void smg_show_num(uint16_t num)//num<1000
{
  uint8_t ge,shi,bai;
  
  if(num >= 0 && num < 10)
  {
    SMG_Show(7,SMG_DuanNum[num]);
  }
  else if(num >= 10 && num < 100)
  {
    ge = num%10;
    shi = num/10;
    SMG_Show(7,SMG_DuanNum[ge]);
    SMG_Show(6,SMG_DuanNum[shi]);
  }
  else if(num >= 100 && num < 1000)
  {
    ge = num%10;
    shi = num/10%10;
    bai = num/100;
    SMG_Show(7,SMG_DuanNum[ge]);
    SMG_Show(6,SMG_DuanNum[shi]);
    SMG_Show(5,SMG_DuanNum[bai]);
  }
  
  
}

void SMG_Show_Temp(void)
{
  //湿度显示  62.3
  
  uint16_t humi_val = (uint16_t)(humidity * 10);
  uint8_t  humi_shi = humi_val/100;
  uint8_t  humi_ge = (humi_val%100)/10;
  uint8_t  humi_point = humi_val%10;
  
  SMG_Show(0,SMG_DuanNum[humi_shi]);
  SMG_Show(1,SMG_DuanNum[humi_ge]|0x01);
  SMG_Show(2,SMG_DuanNum[humi_point]);
  SMG_Show(3,0x6E);
  
  
  uint16_t temp_val = (uint16_t)(temperature * 10);
  uint8_t  temp_shi = temp_val/100;
  uint8_t  temp_ge = (temp_val%100)/10;
  uint8_t  temp_point = temp_val%10;
  
  SMG_Show(4,SMG_DuanNum[temp_shi]);
  SMG_Show(5,SMG_DuanNum[temp_ge]|0x01);
  SMG_Show(6,SMG_DuanNum[temp_point]);
  SMG_Show(7,0x9C);
  

}



