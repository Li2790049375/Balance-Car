#include "stm32f10x.h"                  // Device header
#include "Delay.h"

void IIC_WSCL(uint8_t x)
{
	GPIO_WriteBit(GPIOB,GPIO_Pin_10,(BitAction)x);
}

void IIC_WSDA(uint8_t x)
{
	GPIO_WriteBit(GPIOB,GPIO_Pin_11,(BitAction)x);
}

uint8_t IIC_RSDA()
{
	uint8_t x;
	x = GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11);
	return x;
}

void IIC_Init()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef a;
	a.GPIO_Mode = GPIO_Mode_Out_OD;
	a.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
	a.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&a);
	
	GPIO_SetBits(GPIOB,GPIO_Pin_10 | GPIO_Pin_11);
}

void IIC_Start()
{
	IIC_WSDA(1);
	IIC_WSCL(1);
	IIC_WSDA(0);
	IIC_WSCL(0);
}

void IIC_Stop()
{
	IIC_WSCL(0);
	IIC_WSDA(0);
	IIC_WSCL(1);
	IIC_WSDA(1);
}

void IIC_SendByte(uint8_t Byte)
{
	uint8_t i;
	for(i=0;i<8;i++)
	{
		IIC_WSDA(!!(Byte & (0x80 >> i)));
		IIC_WSCL(1);
		IIC_WSCL(0);
	}
}

uint8_t IIC_ReceiveByte()
{
	uint8_t Byte = 0x00,i;
	IIC_WSDA(1);
	for(i=0;i<8;i++)
	{
		IIC_WSCL(1);
		if(IIC_RSDA() == 1){Byte |= (0x80 >> i);}
		IIC_WSCL(0);
	}
	return Byte;
}

void IIC_SendACK(uint8_t ACK)
{
	IIC_WSDA(ACK);
	IIC_WSCL(1);
	IIC_WSCL(0);
}

uint8_t IIC_ReceiveACK()
{
	uint8_t ACK;
	IIC_WSDA(1);
	IIC_WSCL(1);
	ACK = IIC_RSDA();
	IIC_WSCL(0);
	return ACK;
}
