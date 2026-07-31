#include "stm32f10x.h"                  // Device header

void PWM_Init()
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef a;
	a.GPIO_Mode = GPIO_Mode_AF_PP;
	a.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	a.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&a);
	
	TIM_InternalClockConfig(TIM2);
	
	TIM_TimeBaseInitTypeDef b;
	b.TIM_ClockDivision = TIM_CKD_DIV1;
	b.TIM_CounterMode = TIM_CounterMode_Up ;
	b.TIM_Period = 100 - 1;
	b.TIM_Prescaler = 36 - 1;
	b.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2,&b);
	
	TIM_Cmd(TIM2,ENABLE);
	
	TIM_OCInitTypeDef c;
	TIM_OCStructInit(&c);
	c.TIM_OCMode = TIM_OCMode_PWM1 ;
	c.TIM_OCPolarity = TIM_OCPolarity_High;
	c.TIM_OutputState  = TIM_OutputState_Enable;
	c.TIM_Pulse = 0;
	TIM_OC1Init(TIM2,&c);
	TIM_OC2Init(TIM2,&c);
	
}

void PWM_SetCompare1(uint16_t Compare)
{
	TIM_SetCompare1(TIM2,Compare);
}

void PWM_SetCompare2(uint16_t Compare)
{
	TIM_SetCompare2(TIM2,Compare);
}
