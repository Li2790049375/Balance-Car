#include "stm32f10x.h"                  // Device header

void Encoder_Init()
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef a;
	a.GPIO_Mode = GPIO_Mode_IPU;
	a.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
	a.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&a);
	
	TIM_InternalClockConfig(TIM3);
	
	TIM_TimeBaseInitTypeDef b;
	b.TIM_ClockDivision = TIM_CKD_DIV1;
	b.TIM_CounterMode = TIM_CounterMode_Up ;
	b.TIM_Period = 65535;
	b.TIM_Prescaler = 0;
	b.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM3,&b);
	
	TIM_ICInitTypeDef c;
	TIM_ICStructInit(&c);

	c.TIM_Channel = TIM_Channel_1;
	c.TIM_ICFilter = 0xF;
	TIM_ICInit(TIM3,&c);

	c.TIM_Channel = TIM_Channel_2;
	c.TIM_ICFilter = 0xF;
	TIM_ICInit(TIM3,&c);

	TIM_EncoderInterfaceConfig(TIM3,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Rising);
	
	TIM_Cmd(TIM3,ENABLE);




	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	// GPIO_InitTypeDef a;
	a.GPIO_Mode = GPIO_Mode_IPU;
	a.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
	a.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&a);
	
	TIM_InternalClockConfig(TIM4);
	
	// TIM_TimeBaseInitTypeDef b;
	b.TIM_ClockDivision = TIM_CKD_DIV1;
	b.TIM_CounterMode = TIM_CounterMode_Up ;
	b.TIM_Period = 65535;
	b.TIM_Prescaler = 0;
	b.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM4,&b);
	
	// TIM_ICInitTypeDef c;
	TIM_ICStructInit(&c);

	c.TIM_Channel = TIM_Channel_1;
	c.TIM_ICFilter = 0xF;
	TIM_ICInit(TIM4,&c);

	c.TIM_Channel = TIM_Channel_2;
	c.TIM_ICFilter = 0xF;
	TIM_ICInit(TIM4,&c);

	TIM_EncoderInterfaceConfig(TIM4,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Falling);
	
	TIM_Cmd(TIM4,ENABLE);
}

int16_t Encoder_Get(uint8_t n)
{
	int16_t Temp;
	
	if(n == 1)
	{
		Temp=TIM_GetCounter(TIM3);
		TIM_SetCounter(TIM3,0);

	}
	else if(n == 2)
	{
		Temp=TIM_GetCounter(TIM4);
		TIM_SetCounter(TIM4,0);

	}

	return Temp;
}
