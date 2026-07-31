#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>

uint16_t RXData,RXFlag;

void Serial_Init()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	
	GPIO_InitTypeDef a;
	a.GPIO_Mode = GPIO_Mode_AF_PP;
	a.GPIO_Pin = GPIO_Pin_9;
	a.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&a);
	
	a.GPIO_Mode = GPIO_Mode_IPU;
	a.GPIO_Pin = GPIO_Pin_10;
	a.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&a);
	
	USART_InitTypeDef b;
	b.USART_BaudRate = 9600;
	b.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	b.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
	b.USART_Parity = USART_Parity_No;
	b.USART_StopBits = USART_StopBits_1;
	b.USART_WordLength = USART_WordLength_8b;	
	USART_Init(USART1,&b);
	
	USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef c;
	c.NVIC_IRQChannel = USART1_IRQn;
	c.NVIC_IRQChannelCmd = ENABLE;
	c.NVIC_IRQChannelPreemptionPriority = 0;
	c.NVIC_IRQChannelSubPriority = 0;
	
	NVIC_Init(&c);
	
	USART_Cmd(USART1,ENABLE);
}

void Send_Byte(uint8_t Byte)
{
	USART_SendData(USART1,Byte);
	while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);
}

void Send_Array(uint32_t *Array)
{
	uint16_t i;
	for(i=0;Array[i]!=0;i++)
	{
		Send_Byte(Array[i]);
	}
}

void Send_String(char *String)
{
	uint16_t i;
	for(i=0;String[i]!=0;i++)
	{
		Send_Byte(String[i]);
	}
}

uint32_t Send_Pow(uint32_t X)
{
	uint32_t Result = 1;
	while(X--)
	{
		Result *= 10;
	}
	return Result;
}

void Send_Number(uint16_t Number,uint32_t Length)
{
	uint32_t i;
	for(i=0;i<Length;i++)
	{
		Send_Byte(Number / Send_Pow(Length - i - 1) % 10 + '0' );
	}
}

int fputc(int ch,FILE *f)
{
	Send_Byte(ch);
	return ch;
}

void Serial_Printf(char *format, ...)
{
	char String[100];
	va_list arg;
	va_start(arg, format);
	vsprintf(String, format, arg);
	va_end(arg);
	Send_String(String);
}

void USART1_IRQHandler()
{
	if(USART_GetITStatus(USART1,USART_IT_RXNE) == SET)
	{
		RXData = USART_ReceiveData(USART1);
		RXFlag = 1;
		USART_ClearITPendingBit(USART1,USART_IT_RXNE);
	}
}	

uint16_t RX_GetFlag()
{
	if(RXFlag == 1)
	{
		RXFlag = 0;
		return 1;
	}	
	else
	{
	return 0;
	}
}
