#include "oled.h"


//写命令
void OLED_Write_Cmd(uint8_t cmd) 
{
	HAL_I2C_Mem_Write(&hi2c2,0x78,0x00,I2C_MEMADD_SIZE_8BIT,&cmd,1,1000);
}

//写数据
void OLED_Write_Data(uint8_t dat) 
{
	HAL_I2C_Mem_Write(&hi2c2,0x78,0x40,I2C_MEMADD_SIZE_8BIT,&dat,1,1000);
}


void OLED_Init(void)
{
	uint8_t init_cmd[]={
		0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00, 0x40,0xA1, 0xC8, 0xDA,
		0x12, 0x81, 0xCF, 0xD9, 0xF1, 0xDB, 0x40, 0xA4, 0xA6,0x8D, 0x14,
		0xAF};
	for(int i = 0; i < 23; i++)
	{

		OLED_Write_Cmd(init_cmd[i]);
	}

}

void OLED_Full(uint8_t dat)
{
	for(int i = 0; i < 8;i++)
	{
		OLED_Write_Cmd(0xB0+i);
		OLED_Write_Cmd(0x00); //列的低四位
		OLED_Write_Cmd(0x10); //列的高三位

		for(int j = 0; j < 128;j++)
		{
			OLED_Write_Data(dat);
		}
	}
	

}

//page必须是0-7
void OLED_Show_Char(uint8_t page,uint8_t col,uint8_t ch)
{
	uint8_t ch_index = ch - 32;
	OLED_Write_Cmd(0xB0+page);
	OLED_Write_Cmd(0x00 + (col & 0x0f)); //列的低四位    
	OLED_Write_Cmd(0x10 + ((col>>4) & 0x07)); //列的高三位

	for(int j = 0; j < 8;j++)
	{
		OLED_Write_Data(ascii_16x8[ch_index][j]);
	}
	
	OLED_Write_Cmd(0xB0+page+1);
	OLED_Write_Cmd(0x00 + (col & 0x0f)); //列的低四位    
	OLED_Write_Cmd(0x10 + ((col>>4) & 0x07)); //列的高三位

	for(int j = 8; j < 16;j++)
	{
		OLED_Write_Data(ascii_16x8[ch_index][j]);
	}
}


void OLED_Show_String(uint8_t page,uint8_t col,char *string)
{
	uint8_t offset = 0;
	while(*string != '\0')
	{
		if(col+offset > 120) break;
		OLED_Show_Char(page,col+offset,*string); 
		
		string++;
		offset += 8;
	}
}


void OLED_Show_Chinese(uint8_t page,uint8_t col,uint8_t idx)
{

	OLED_Write_Cmd(0xB0+page);
	OLED_Write_Cmd(0x00 + (col & 0x0f)); //列的低四位    
	OLED_Write_Cmd(0x10 + ((col>>4) & 0x07)); //列的高三位

	for(int j = 0; j < 16;j++)
	{
		OLED_Write_Data(zh16x16[idx][j]);
	}
	
	OLED_Write_Cmd(0xB0+page+1);
	OLED_Write_Cmd(0x00 + (col & 0x0f)); //列的低四位    
	OLED_Write_Cmd(0x10 + ((col>>4) & 0x07)); //列的高三位

	for(int j = 16; j < 32;j++)
	{
		OLED_Write_Data(zh16x16[idx][j]);
	}
}


void OLED_Show_Num(uint8_t page,uint8_t col,uint32_t num,uint8_t len)
{
	uint8_t i =0;
	uint8_t num_buf[10];
	uint8_t offset = 0;
	//拆分成一个数字进行转换
	for(i = 0;i < len; i++)
	{
		num_buf[i] = num % 10;
		num /= 10;
		
	}
	
	for(i = len; i > 0; i--)
	{
		
		if(col+offset > 120) break;
		OLED_Show_Char(page,col+offset,num_buf[i - 1] + 48);
		
		offset+=8;
	}


}
void OLED_Test(void)
{
	OLED_Init();

	OLED_Full(0x00);
	HAL_Delay(1000);

	OLED_Full(0xFF);
	HAL_Delay(1000);

	OLED_Full(0x00);
	HAL_Delay(1000);

	// OLED_Write_Cmd(0xB0);
	// OLED_Write_Cmd(0x00); //列的低四位
	// OLED_Write_Cmd(0x10); //列的高三位

	// for(int j = 0; j < 128;j++)
	// {
	// 	OLED_Write_Data(0xAA);
	// }
	
//	uint8_t sendBuffer[] = {0x00,0x00,0xC0,0x38,0xE0,0x00,0x00,0x00,0x20,0x3C,0x23,0x02,0x02,0x27,0x38,0x20};/*"A",0*/
//	OLED_Write_Cmd(0xB0);
//	OLED_Write_Cmd(0x00); //列的低四位
//	OLED_Write_Cmd(0x10); //列的高三位

//	for(int j = 0; j < 8;j++)
//	{
//		OLED_Write_Data(sendBuffer[j]);
//	}
//	
//	OLED_Write_Cmd(0xB1);
//	OLED_Write_Cmd(0x00); //列的低四位
//	OLED_Write_Cmd(0x10); //列的高三位

//	for(int j = 8; j < 16;j++)
//	{
//		OLED_Write_Data(sendBuffer[j]);
//	}
	OLED_Show_Char(2,50,'B');
	OLED_Show_String(4,7,"Hello");
	OLED_Show_Chinese(6,9,0);
	OLED_Show_Num(1,2,123,3);
	while(1)
	{
		

	}
}


