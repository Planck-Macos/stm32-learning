/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include <stdio.h>
#include "loop_buffer.h"
#include <string.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t receive[2];
uint8_t receiveData_char;
loop_buffer_t bd_uart_loop_buffer;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */


void send_data(uint32_t i,uint32_t j)
{
	uint8_t frame[6];//存放数据帧，长度为6=帧头1+两个Btye数据2+帧尾1
	
	frame[0]=0x23;//#
	
	//假设i的数据为1234
	//低位先行
	
	frame[1]=(uint8_t)(i&0xFF);//34
	frame[2]=(uint8_t)((i>>8)&0xFF);//12
	frame[3]=(uint8_t)(j&0xFF);
	frame[4]=(uint8_t)((j>>8)&0xFF);
	
	frame[5]=0x40;//@
	
	HAL_UART_Transmit(&huart1,frame,sizeof(frame),HAL_MAX_DELAY);
}


/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void parse_gps(note_t *read_data)
{
	char *data=(char*)read_data->data;
	//数据为：$GNRMC,093235.000,V,0000.00000,N,00000.00000,E,000.0,000.0,040226,,,N*64
	int string_count=0;
	int char_count=0;
	
	char file[13][20]={0};//采用二维数组存储每一个子字符串，一维为字符串的数目，二维存储字符的数目
	for(int i=0;data[i]!='\0';i++)
	{
		if(data[i]==',')
		{
			file[string_count][char_count]='\0';
			char_count=0;
			string_count++;
		}
		else
		{
			if(char_count<20)
			{
				file[string_count][char_count]=data[i];
				char_count++;
			}
			
		}
	}
		
	//数据为：$GNRMC,093235.000,V,0000.00000,N,00000.00000,E,000.0,000.0,040226,,,N*64
	
	//utc时间
	int utc_hour=(file[1][0]-'0')*10+(file[1][1]-'0');
	int utc_min=(file[1][3]-'0')*10+(file[1][4]-'0');
	int utc_sec=(file[1][4]-'0')*10+(file[1][5]-'0');
	printf("UTC时间为:%d%d%d",utc_hour,utc_min,utc_sec);
	
	int beijing_hour = (utc_hour+8)%24;
	printf("北京时间为：%d%d%d",beijing_hour,utc_min,utc_sec);

	//utc日期
	int day=(file[9][0]-'0')*10+(file[9][1]-'0');
	int month=(file[9][2]-'0')*10+(file[9][3]-'0');
	int year=2000+(file[9][4]-'0')*10+(file[9][5]-'0');
	
	if((month>=1&&month<=12)&&(day>=1&&day<=31))
	{
		printf("日期原始值：%s",file[9]);
		printf("日期：%d年%d月%d日",year,month,day);
	}
	else
	{
		printf("日期格式异常：%s\r\n",file[9]);
	}
	
	//纬度 格式为ddmm.mmmm 
  //步骤：1.找到纬度字符串，2.提取小数点位置，3.转化为度分格式
	double latitude=0.0;
  char *point_position=strchr(file[3],'.');//参数为字符串和要查找的字符，返回值为指向该字符的指针
  int degree=0;
  double minutes=0.0;
  double fac_min=0.0;
  double div=10.0;
  //提取度数部分
  for(int i=0;i<2;i++)
  {
    degree=degree*10+(file[3][i]-'0');
  }

  //提取小数点前面的分
  for(int i=2;i<(point_position-file[3]);i++)
  {
	minutes=minutes*10+(file[3][i]-'0');
  }
  //提取小数点后面的分
  for(int i=1;i<(point_position[i]!='\0');i++)
  {
	fac_min=fac_min+(file[3][(point_position-file[3])+i]-'0')/div;
	div=div*10.0;
  }

  latitude=degree*100.0+minutes+fac_min;

  int lat_degree=(int)(latitude/100);//39
  double lat_min_part=latitude-lat_degree*100.0;//3905.75754-3900=05.75754
  int lat_min=(int)lat_min_part;//05
  double lat_seconds = (lat_min_part - lat_min) * 60.0;//0.75754*60=45.4524

  //printf("纬度：%d度%d分%f秒\r\n",lat_degree,lat_min,lat_seconds);


  //经度 格式为dddmm.mmmm
  double longitude=0.0;
  char *point_position2=strchr(file[5],'.');
  int degree2=0;
  double minutes2=0.0;
  double fac_min2=0.0;
  double div2=10.0;

   //提取度数部分
  for(int i=0;i<2;i++)
  {
    degree2=degree2*10+(file[5][i]-'0');
  }

  //提取小数点前面的分
  for(int i=2;i<(point_position2-file[5]);i++)
  {
	minutes2=minutes2*10+(file[5][i]-'0');
  }
  //提取小数点后面的分
  for(int i=1;i<(point_position2[i]!='\0');i++)
  {
	fac_min2=fac_min2+(file[5][(point_position2-file[5])+i]-'0')/div2;
	div2=div2*10.0;
  }

  longitude=degree2*100.0+minutes2+fac_min2;

  int lon_degree=(int)(longitude/100);//39
  double lon_min_part=longitude-lon_degree*100.0;//3905.75754-3900=05.75754
  int lon_min=(int)lon_min_part;//05
  double lon_seconds = (lon_min_part - lon_min) * 60.0;//0.75754*60=45.4524

  //printf("经度：%d度%d分%f秒\r\n",lon_degree,lon_min,lon_seconds);

}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

	uint8_t ret;
	note_t read_data;
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_USART1_UART_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */
  
	//HAL_UART_Receive_IT(&huart1,receive,2);
	//HAL_UART_Receive_DMA(&huart1,receive,2);//使用了DMA来触发中断，而不是再一个字节一个字节的触发中断
	HAL_UART_Receive_IT(&huart3,&receiveData_char,1);
	loop_buffer_init(&bd_uart_loop_buffer);
	
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  
  
  //包含printf函数的串口重定向
	//printf("Hello,Tianjin");
	
	uint32_t i,j=100;
  while (1)
  {
	  
	  /*
	  使用USART来发送数据
	  HAL_UART_Transmit(&huart1,(uint8_t*)"Hello,TianJin\r\n",15,100);
	  HAL_Delay(1000);
	  */
	  
	  //使用USART来接收数据
//    HAL_UART_Receive(&huart1,receive,2,HAL_MAX_DELAY);
	  /*有无I T代表 非是阻塞式发送/接收，
	  有IT直接触发中断，一个一个的发送/接收，无IT是事件性质触发中断，一组一组的发送/接收*/
//	  HAL_UART_Transmit(&huart1,receive,2,100);
//	  

//	  if(receive[0]=='L'&&receive[1]=='0')
//	  {
//		HAL_GPIO_WritePin(GPIOC, LED0_Pin, GPIO_PIN_SET);
//	  }
//	  else if(receive[0]=='L'&&receive[1]=='1')
//	  {
//		HAL_GPIO_WritePin(GPIOC, LED1_Pin, GPIO_PIN_SET);
//	  }
	  
	  
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	
	
	//接收数据测试所用
	
//	for(i=0;i<j;i++)
//	{
//		//printf("#%d,%d@\r\n",i,j);//十进制
//		send_data(i,j);
//		
//		HAL_Delay(500);
//	}
	
	
	//读取
	ret = read_data_from_loop_buffer(&bd_uart_loop_buffer,&read_data);
	if(ret==0)
	{
		//printf("PrintData:len:%d,data:%s\r\n",read_data.len,read_data.data);
		//数据的处理
		if(strncmp((const char *)read_data.data,"$GNRMC",6)==0)
		{
			printf("PrintData:len:%d,data:%s\r\n",read_data.len,read_data.data);
			
			parse_gps(&read_data);
		}
		else
		{
			printf("No found\r\n");
		}
	}
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
