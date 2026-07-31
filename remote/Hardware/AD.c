#include "stm32f10x.h"                  // Device header
#include "Delay.h"

void AD_Init()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	
	GPIO_InitTypeDef a;
	a.GPIO_Mode = GPIO_Mode_AIN;
	a.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
	a.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&a);
	
	ADC_InitTypeDef b;
	b.ADC_ContinuousConvMode = DISABLE;
	b.ADC_DataAlign = ADC_DataAlign_Right;
	b.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
	b.ADC_Mode = ADC_Mode_Independent;
	b.ADC_NbrOfChannel = 1;
	b.ADC_ScanConvMode = DISABLE;
	ADC_Init(ADC1,&b);
	
	ADC_Cmd(ADC1,ENABLE);
	
	ADC_ResetCalibration(ADC1);
	while(ADC_GetResetCalibrationStatus(ADC1));
	ADC_StartCalibration(ADC1);
	while(ADC_GetCalibrationStatus(ADC1));
	
//	ADC_SoftwareStartConvCmd(ADC1,ENABLE);
}

uint16_t AD_GetValue(uint8_t ADC_Channel)
{
	ADC_RegularChannelConfig(ADC1,ADC_Channel,1,ADC_SampleTime_1Cycles5);
//	Delay_us(1);
	ADC_SoftwareStartConvCmd(ADC1,ENABLE);
	while(ADC_GetFlagStatus(ADC1,ADC_FLAG_EOC)==RESET);
	
	return ADC_GetConversionValue(ADC1);
}
