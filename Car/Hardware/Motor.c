#include "stm32f10x.h"                  // Device header
#include "PWM.h"

void Motor_Init()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef a;
	a.GPIO_Mode = GPIO_Mode_Out_PP;
	a.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
	a.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&a);
	
	PWM_Init();
}

void Motor_SetSpeed(uint8_t n,int16_t Speed)
{
	if(n == 1)
	{
		if(Speed >= 0)
		{
		GPIO_SetBits(GPIOB,GPIO_Pin_12);
		GPIO_ResetBits(GPIOB,GPIO_Pin_13);	
		PWM_SetCompare1(Speed > 100 ? 100 : Speed);
		}
		else
		{
		GPIO_SetBits(GPIOB,GPIO_Pin_13);
		GPIO_ResetBits(GPIOB,GPIO_Pin_12);	
		PWM_SetCompare1(-Speed > 100 ? 100 : -Speed);
		}
	}
	else if(n == 2)
	{
		if(Speed >= 0)
		{
		GPIO_SetBits(GPIOB,GPIO_Pin_15);
		GPIO_ResetBits(GPIOB,GPIO_Pin_14);	
		PWM_SetCompare2(Speed > 100 ? 100 : Speed);
		}
		else
		{
		GPIO_SetBits(GPIOB,GPIO_Pin_14);
		GPIO_ResetBits(GPIOB,GPIO_Pin_15);	
		PWM_SetCompare2(-Speed > 100 ? 100 : -Speed);
		}
	}
	
}
