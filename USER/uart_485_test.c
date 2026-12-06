/***********************************************************************
文件名称：main.C
功    能：RS485通讯测试
实验平台：基于STM32F407VET6 开发板
***********************************************************************/
#include "main.h"	
#include "sci.h"


int main_uart_485(void)//as init function
{
	/*
		系统时钟配置在system_stm32f4xx.c 文件中的SystemInit()函数中实现，复位后直接在启动文件中运行
	*/
	USART_Configuration();
//	NVIC_Configuration();
	RS_485_RX_EN;  		//485接收使能
	/*
	while(1)
	{
		if(RS485_REC_Flag == 1)	   //判断是否接收到一屏数据
		{
			RS485_REC_Flag = 0;
			RS485_Send_Data(RS485_buff,RS485_rec_counter);
			RS485_rec_counter = 0;
		}
	}
	*/
}

void rs485_echo(void)
{
	
	if(RS485_REC_Flag == 1)    //判断是否接收到一屏数据
	{
		RS485_REC_Flag = 0;
		RS485_Send_Data(RS485_buff,RS485_rec_counter);
		RS485_rec_counter = 0;
	}

}

