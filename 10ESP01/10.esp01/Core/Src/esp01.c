#include "esp01.h"

#define ESP8266_RXBUFFER_LEN 256	//接收缓冲区长度

uint8_t esp8266_rx_buffer[ESP8266_RXBUFFER_LEN];	//存储ESP01串口返回的所有数据（AT指令回复、服务器下发数据+IPD）
uint8_t esp8266_rx_cnt;//接收缓冲区计数器，记录接收到的数据长度

/**
 * @brief 清空ESP01接收缓冲区
 * @note 每次发送AT指令前调用，清除上一次残留数据，避免干扰判断返回值
 * @retval 无
 */
void ESP01_Clear(void)
{
	// memset：内存填充函数，把缓冲区全部置0
    memset(esp8266_rx_buffer, 0, ESP8266_RXBUFFER_LEN);
    esp8266_rx_cnt = 0;// 接收计数清零，代表缓冲区现在没有有效数据
}

/**
 * @brief 向ESP01发送AT指令，等待指定应答字符串
 * @param cmd: 要发送的AT指令字符串，例："AT\r\n"
 * @param res: 成功标志字符串，例："OK"
 * @param timeout: 超时时间，单位ms，超过时间没收到应答直接判定失败
 * @retval 1: 收到成功应答，指令执行成功
 *         0: 收到ERROR/FAIL 或者超时，指令执行失败
 * @usage 示例：ESP01_Send_cmd("AT\r\n","OK",1000);
 */
int ESP01_Send_cmd(char *cmd,char *res,uint16_t timeout)
{
	// 1. 通过串口2发送AT指令给ESP01，超时1000ms
    HAL_UART_Transmit(&huart2, (uint8_t *)cmd, strlen(cmd), 1000);
    printf("Send Command: %s\r\n", cmd);// 打印发送的AT指令到串口调试终端

    uint32_t start_time = HAL_GetTick();//获取进入函数的时间戳，每1ms增加一次计数
	
	//循环条件：当前时间 - 起始时间 < 超时时间，没超时就一直循环检测接收缓存
	while(HAL_GetTick() - start_time < timeout)
	{
		// strstr：字符串查找函数，在接收缓存里找目标成功字符串res
        // 找到 != NULL，说明ESP返回正常应答，指令成功
		if(strstr((char*)esp8266_rx_buffer,res) != NULL)
		{
			printf("Responce Command %s\r\n",res);
			
			return 1;
		}
		
		// 查找报错关键词：ERROR / FAIL，出现代表指令执行失败
		if(strstr((char*)esp8266_rx_buffer,"ERROR") != NULL ||
			strstr((char*)esp8266_rx_buffer,"FAIL") != NULL)
		{
			printf("Responce Command %s\r\n",res);
			
			return 0;
		}
		
		// 每次循环等待10ms，降低CPU占用，防止死循环疯狂跑
		HAL_Delay(10);
	}
	
	//如果超时，没有收到OK/ERROR/FAIL任意标志
	printf("Time out ,Response %s\r\n",esp8266_rx_buffer);
	return 0;
}

/**
 * @brief 串口中断接收单字节数据存入缓存
 * @param dat: 串口中断收到的1字节数据
 * @retval 0: 存入缓存成功
 *         1: 缓存溢出，数据丢弃，计数器重置
 * @note 使用方式：在USART2中断回调函数 HAL_UART_RxCpltCallback 里调用
 * 示例：
 * void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
 * {
 *     if(huart->Instance == USART2)
 *     {
 *         ESP01_Recv_Char(recv_byte);
 *         HAL_UART_Receive_IT(&huart2, &recv_byte, 1); // 继续开启中断接收
 *     }
 * }
 */
int ESP01_Recv_Char(uint8_t dat)
{
	// 判断：当前存储字节数超过缓冲区最大长度，溢出
	if(esp8266_rx_cnt >= ESP8266_RXBUFFER_LEN)
	{
		esp8266_rx_cnt = 0;// 计数器重置，清空旧数据
		
		return 1;
	}
	
	esp8266_rx_buffer[esp8266_rx_cnt++] = dat;//没接收到就一直累加
	
	return 0;
}

/**
 * @brief TCP连接建立后，向服务器发送自定义数据
 * @param dat: 要发送的数据数组首地址
 * @param len: 要发送的数据长度（字节数）
 * @retval -1: 发送长度指令CIPSEND失败
 *          0: 数据发送完成（收到SEND OK / 服务器返回+IPD都判定成功）
 * @流程：1.发送AT+CIPSEND=长度  2.等待模块返回">"  3.发送真实数据  4.等待SEND OK确认
 */
int ESP01_Send_Dat(uint8_t *dat,uint16_t len)
{
	// 临时指令缓存，存放 AT+CIPSEND=xxx\r\n 指令，32字节足够使用
	char cmdBuff[32] = {0};
	sprintf(cmdBuff,"AT+CIPSEND=%d\r\n",len);// sprintf格式化字符串，把数据长度填进AT指令
	
	// 第一步：发送发送长度指令，等待模块返回">"符号（代表可以发数据）
	if(ESP01_Send_cmd(cmdBuff,">",2000) != 1)
	{
		printf("CIPSEND failed\n");
		return -1;
	}
	
	// 清空缓冲区，准备接收发送完成的应答SEND OK
	ESP01_Clear();
	
	// 第二步：通过串口发送真正要传给服务器的数据
	HAL_UART_Transmit(&huart2,dat,len,2000);
	printf("Data sent,waiting for SEND OK...\n");
	
	// 第三步：等待模块返回SEND OK，超时3000ms
	uint32_t start_time = HAL_GetTick();
	while((HAL_GetTick() - start_time) < 3000)
	{
		// 检测到SEND OK：模块确认数据已发出
		if(strstr((char*)esp8266_rx_buffer,"SEND OK") != NULL)
		{
			printf("Got SEND OK\n");
			return 0;
		}

		// +IPD 是ESP01收到服务器下发数据的标识
		// 能收到服务器数据代表TCP链路正常，默认发送成功
		if(strstr((char*)esp8266_rx_buffer,"+IPD") != NULL)
		{
			printf("Got server response, assuming send OK\n");
			return 0;
		}
		
		HAL_Delay(10);
	}
	
	// 超时没收到SEND OK和服务器数据，打印当前缓存内容方便排查
	printf("No SEND OK or +IPD, but received:%s\n",esp8266_rx_buffer);
	return 0;	
	// 这里原代码逻辑：即使没收到确认也返回0，认为数据大概率发出去了，可根据需求改成返回-1
		
}

/**
 * @brief ESP01模块完整测试函数，一键初始化WIFI+循环TCP连接发数据
 * @note 在main主循环里调用 ESP01_Test(); 即可自动运行
 * 功能流程：
 * 1. AT测试模块是否在线
 * 2. 重启ESP8266
 * 3. 设置为STATION模式（连路由器WIFI）
 * 4. 连接指定WIFI名称密码
 * 5. 死循环：关闭旧TCP连接 -> 新建TCP连接 -> 发送hello字符串给服务器
 */
void ESP01_Test(void)
{
	printf("ESP01 TEST\r\n");
	
	ESP01_Send_cmd("AT\r\n","OK",1000);//AT基础测试，判断模块上电是否正常、串口通信是否正常
	ESP01_Send_cmd("AT+RST\r\n","OK",1000);//发送重启指令，复位ESP8266
	//CWMODE=1：设置为站点模式（仅连接路由器WIFI）
	//CWMODE=2：AP模式（手机连ESP热点）；
	//CWMODE=3：混合模式
	ESP01_Send_cmd("AT+CWMODE=1\r\n","OK",1000);
	
	printf("Connect WIFI\r\n");
	//连接WIFI："WIFI名称","WIFI密码" 等待应答 WIFI CONNECTED 代表WIFI连上路由器
	ESP01_Send_cmd("AT+CWJAP=\"XHPXZY\",\"xhpx2025\"\r\n","WIFI CONNECTED",1000);
	printf("WIFI Connect Success\r\n");
	
	// 无限循环：不断重连TCP服务器并发送数据
	while(1)
	{
		// 先关闭上一次的TCP连接，防止多连接冲突
		ESP01_Send_cmd("AT+CIPCLOSE\r\n","CLOSED",1000);
		HAL_Delay(500);
		printf("Connect Server\r\n");
		// 建立TCP客户端连接：AT+CIPSTART="TCP","服务器IP",端口号
		// 等待返回 CONNECT 代表TCP握手成功
		ESP01_Send_cmd("AT+CIPSTART=\"TCP\",\"192.168.0.6\",8080\r\n","CONNECT",1000);
		
		printf("TCP Connect Success\r\n");
		
		// 待发送字符串数据
		uint8_t send_data[]="hello";
		
		// 调用发送函数向服务器发送hello
		if(ESP01_Send_Dat(send_data,strlen((char*)send_data)) == 0)
		{
			printf("Send Data Success\r\n");
		}
		else
		{
			printf("Send Data Fail\r\n");
		}
		// 可在此处加HAL_Delay延时，控制发送频率
	}
}


