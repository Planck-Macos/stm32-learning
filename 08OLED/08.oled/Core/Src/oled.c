#include "oled.h"
#include "font.h"


void OLED_Write_CMD(uint8_t cmd)
{

	//函数的参数解释：I2C的触发外设、从机地址、（从机内部子地址，这是命令or数据）、子地址长度（MemAddress 是 1 字节（8 位））、要发送的数据、字节数、超时
	HAL_I2C_Mem_Write(&hi2c2,0x78,0x00,I2C_MEMADD_SIZE_8BIT,&cmd,1,1000);
}

void OLED_Write_Data(uint8_t dat)
{

	HAL_I2C_Mem_Write(&hi2c2,0x78,0x40,I2C_MEMADD_SIZE_8BIT,&dat,1,1000);
	
}

void OLED_Init()
{
	uint8_t init_cmd[]={
	0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00, 0x40,0xA1, 0xC8,0xDA,
	0x12, 0x81, 0xCF, 0xD9, 0xF1, 0xDB, 0x40, 0xA4, 0xA6,0x8D,0x14,
	0xAF};//规定的初始化命令，查手册得到
	
	for(int i = 0; i < 23; i++)
	{
		OLED_Write_CMD(init_cmd[i]);
	}
}


void OLED_FULL(uint8_t dat)		//既可以填满：写0XFF  又可以清空：写0X00
{
	for(int j = 0;j < 8;j++)
	{
		OLED_Write_CMD(0xB0 + j);//OLED的第一页
		OLED_Write_CMD(0x00);//列的低四位
		OLED_Write_CMD(0x10);//列的高三位
		
		for(int i = 0;i < 128;i++)
		{
			OLED_Write_Data(dat);
		}
	}
}

void OLED_Test()
{
	OLED_Init();
	
//	OLED_Write_CMD(0xB0);//OLED的第一页
//	OLED_Write_CMD(0x00);//列的低四位
//	OLED_Write_CMD(0x10);//列的高三位
//	
//	for(int i = 0;i < 127;i++)
//	{
//		OLED_Write_Data(0xAA);
//	}
	
	OLED_FULL(0xff);
	
	HAL_Delay(1000);
	
	OLED_FULL(0x00);
	
}

void OLED_Show_Char(uint8_t page,uint8_t col,uint8_t ch)
{	//参数为  页  列  需要显示的字符
	uint8_t ch_index = ch - 32;//将字符的ASNCII码值再减去空格的就是该字符在该字模数组中对应的下标索引值
	//数据是8列16行，所以分为2页
	OLED_Write_CMD(0xB0 + page);
	OLED_Write_CMD(0x00 + (col&0x0f));//发送低四位数据
	OLED_Write_CMD(0x10 + ((col>>4) & 0x07));//发送高三位数据
	
	for(int i = 0;i < 8;i++)
	{
		OLED_Write_Data(ascii_16x8[ch_index][i]);
	}
	
	
	OLED_Write_CMD(0xB0 + page + 1);//下一页了，所以+1
	OLED_Write_CMD(0x00 + (col&0x0f));//0000 1111 &col后只会形成0000 后面的四位若col有0则出现0，保留了低四位
	OLED_Write_CMD(0x10 + ((col>>4) & 0x07));
	
	for(int i = 8;i < 16;i++)
	{
		OLED_Write_Data(ascii_16x8[ch_index][i]);
	}
	
}

void OLED_Show_String(uint8_t page,uint8_t col,char* string)
{
	uint8_t col_offset = 0;
	while(*string != '\0')
	{
		if(col + col_offset > 120) break;//防止显示的字符超出 OLED 屏幕的列边界，避免越界显示导致的屏幕乱码或程序异常
		
		OLED_Show_Char(page,col+col_offset,*string);
		string++;
		col_offset += 8;
	}
}



void OLED_Show_Num(uint8_t page,uint8_t col,uint32_t num,uint8_t len)
{
	uint8_t num_buf[8] = {0};
	uint8_t col_offset = 0;
	
	//拆分成一位数放到数组中（没有其他办法，数学方法没办法获取最高位）  
	//	顺序是低位->高位
	for(uint8_t i = 0;i<len;i++)
	{
		num_buf[i] = num % 10;
		num = num / 10;
	}
	
	//反向显示  顺序是从高位->低位
	for(uint8_t i = len;i>0;i--)
	{
		if(col_offset > 120)	break;//防止想要显示的字符超出屏幕右侧
		OLED_Show_Char(page,col+col_offset,num_buf[i-1]+48);
		col_offset +=8;//毕竟一共才128列
		
	}
	
}

//就是显示字符函数的基础上需要修改，把每页显示8列改为显示16列（注意看取模就知道了）
void OLED_Show_Chinese(uint8_t page,uint8_t col,uint8_t idx)
{	//参数为  页  列  需要显示的汉字索引
	
	const unsigned char* cn_data = zh16x16[idx];
	
	//数据是8列16行，所以分为2页
	OLED_Write_CMD(0xB0 + page);
	OLED_Write_CMD(0x00 + (col&0x0f));//发送低四位数据
	OLED_Write_CMD(0x10 + ((col>>4) & 0x07));//发送高三位数据
	
	for(int i = 0;i < 16;i++)
	{
		OLED_Write_Data(cn_data[i]);
	}
	
	
	OLED_Write_CMD(0xB0 + page + 1);//下一页了，所以+1
	OLED_Write_CMD(0x00 + (col&0x0f));//0000 1111 &col后只会形成0000 后面的四位若col有0则出现0，保留了低四位
	OLED_Write_CMD(0x10 + ((col>>4) & 0x07));
	
	for(int i = 16;i < 32;i++)
	{
		OLED_Write_Data(cn_data[i]);
	}
	
}




