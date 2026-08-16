/*点亮LED灯泡
开启时钟，设置输入输出状态，输出
1.经过查询原理图发现，RCT6的8个LED接在PC0-7
2.查询手册的寄存器映像，找到时钟控制RCC的地址为
	0x4002 1000 - 0x4001 13FF，
	再去时钟控制系统开启时钟，起始地址+偏移地址为实际地址
3.时钟使能之后配置GPIO状态，寄存器0就是低端（四个字节里面的低）
4.输出的是PC0端口
*/
int main(void)
{
	unsigned int *ctfclk=(unsigned int *)0x40021018;
	*ctfclk=0x10;
	
	unsigned int *ioclk=(unsigned int *)0x40011000;
	*ioclk=0x01;
	
	unsigned int *outclk=(unsigned int *)0x4001100C;
	*outclk=0x00;//00控制低电平，ON
	*outclk=0x01;//01控制高电平，OFF
	
	
	while(1);
}
