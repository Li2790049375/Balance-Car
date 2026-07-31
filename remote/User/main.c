#include "stm32f10x.h"                  // Device header
#include "OLED.h"
#include "Timer.h"
#include "Key.h"
#include "AD.h"
#include "NRF24L01.h"

uint8_t KeyNum,Key,SendFlag,successRatio,Mode;
uint16_t AD_LH,AD_LV,AD_RH,AD_RV;
int8_t LH,LV,RH,RV;

int8_t Value(uint16_t AD_Value);

int main()
{
	OLED_Init();
	NRF24L01_Init();
	Key_Init();
	Timer_Init();
	AD_Init();


	while(1)
	{
		KeyNum = Key_GetNum();

		if(KeyNum)
		{
			Key = KeyNum;
		}
		if(KeyNum == 9)
		{
			Mode = !Mode;
			OLED_Clear();
		}
		
		AD_LH = AD_GetValue(ADC_Channel_0);
		AD_LV = AD_GetValue(ADC_Channel_1);
		AD_RH = AD_GetValue(ADC_Channel_2);
		AD_RV = AD_GetValue(ADC_Channel_3);

		LH = Value(AD_LH);
		LV = Value(AD_LV);
		RH = Value(AD_RH);
		RV = Value(AD_RV);

		OLED_Printf(0,0,OLED_8X16,"Sig:%02d",successRatio);
		
		if(Mode == 0)
		{
			OLED_Printf(0,16,OLED_8X16,"LH:%+04d",LH);
			OLED_Printf(0,32,OLED_8X16,"LV:%+04d",LV);
			OLED_Printf(64,16,OLED_8X16,"RH:%+04d",RH);
			OLED_Printf(64,32,OLED_8X16,"RV:%+04d",RV);
		}
		else
		{
			if(NRF24L01_Receive() == 1)
			{
				uint8_t ID = NRF24L01_RxPacket[0];
				if(ID == 0x02)
				{
					int8_t PWML = NRF24L01_RxPacket[1];
					int8_t PWMR = NRF24L01_RxPacket[2];
					float Angle = *(float *)&NRF24L01_RxPacket[4];
					float SpeedL = *(float *)&NRF24L01_RxPacket[8];
					float SpeedR = *(float *)&NRF24L01_RxPacket[12];

					OLED_Printf(0,16,OLED_8X16,"Angle:%+06.1f",Angle);
					OLED_Printf(0,32,OLED_8X16,"PWM:%+05d %+05d",PWML,PWMR);
					OLED_Printf(0,48,OLED_8X16,"Spd:%+05.1f %+05.1f",SpeedL,SpeedR);
				}
			}
		}
		OLED_Update();
	}
}

int8_t Value(uint16_t AD_Value)
{
	int16_t Value;

	Value = AD_Value - 2048;

	if(Value > 100)
	{
		Value -= 100;
	}
	else if(Value < -100)
	{
		Value += 100;
	}
	else
	{
		Value = 0;
	}

	Value = Value * 101 / 1949;

	return Value;
}

uint8_t SuccessRatio()
{
	static uint8_t SendFlagArray[10];
	static uint8_t p;
	uint8_t i,SuccessCount;
	
	SendFlagArray[p] = SendFlag;
	p++;
	p %= 10;
	
	SuccessCount = 0;
	for(i = 0;i < 10;i++)
	{
		if(SendFlagArray[i] == 1)
		{
			SuccessCount ++;
		}
	}
	
	return SuccessCount;
}

void TIM1_UP_IRQHandler()
{
 	if(TIM_GetITStatus(TIM1,TIM_IT_Update)==SET)
 	{
		static uint16_t Count;
		Count++;

 		Key_Tick();

		if(Count >= 100)
		{
			Count = 0;

			NRF24L01_TxPacket[0] = Mode;
			NRF24L01_TxPacket[1] = LH;
			NRF24L01_TxPacket[2] = LV;
			NRF24L01_TxPacket[3] = RH;
			NRF24L01_TxPacket[4] = RV;
			NRF24L01_TxPacket[5] = Key;

			SendFlag = NRF24L01_Send();
			
			successRatio = SuccessRatio();

			if(SendFlag)
			{
				Key = 0;
			}
			
		}
		
 
 		TIM_ClearITPendingBit(TIM1,TIM_IT_Update);
 	}
}


