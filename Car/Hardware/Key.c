#include "Delay.h"
#include "stm32f10x.h" // Device header

uint8_t Key_Num;

void Key_Init()
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitTypeDef a;
    a.GPIO_Mode = GPIO_Mode_IPU;
    a.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;
    a.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &a);

    a.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_Init(GPIOB, &a);
}

uint8_t Key_GetNum()
{
    uint8_t Temp;

    if (Key_Num)
    {
        Temp = Key_Num;
        Key_Num = 0;
        return Temp;
    }
    return 0;
}

uint8_t Key_GetState()
{
    if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)
    {
        return 1;
    }
    if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0) == 0)
    {
        return 2;
    }
    if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_5) == 0)
    {
        return 3;
    }
    if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_4) == 0)
    {
        return 4;
    }
    return 0;
}

void Key_Tick()
{
    static uint8_t Count;
    static uint8_t LastState, NowState;

    Count++;
    if (Count >= 20)
    {
        Count = 0;

        LastState = NowState;
        NowState = Key_GetState();

        if (LastState != 0 && NowState == 0)
        {
            Key_Num = LastState;
        }
    }
}
