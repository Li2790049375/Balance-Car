#include "BlueSerial.h"
#include "Encoder.h"
#include "Key.h"
#include "LED.h"
#include "MPU6050.h"
#include "Motor.h"
#include "NRF24L01.h"
#include "OLED.h"
#include "PID.h"
#include "Serial.h"
#include "Timer.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

int16_t PWML, PWMR, PWMAve, PWMDif;
int16_t AX, AY, AZ, GX, GY, GZ;
double AngleACC, AngleGyro, Angle;
double SpeedL, SpeedR, SpeedAve, SpeedDif;

uint8_t KeyNum, RunFlag, Key;

PID_t AnglePID = {.Kp = 8, .Ki = 0.05, .Kd = 50, .OutMax = 100, .OutMin = -100, .OutOffset = 5, .ErrorIntMax = 2300, .ErrorIntMin = -2300};
PID_t SpeedPID = {.Kp = 1.2, .Ki = 0.02, .Kd = 0, .OutMax = 10, .OutMin = -10, .ErrorIntMax = 150, .ErrorIntMin = -150};
PID_t TurnPID = {.Kp = 20, .Ki = 2.5, .Kd = 0, .OutMax = 50, .OutMin = -50, .ErrorIntMax = 30, .ErrorIntMin = -30};

int main()
{
    OLED_Init();
    MPU_Init();
    Timer_Init();
    BlueSerial_Init();
    LED_Init();
    Key_Init();
    Motor_Init();
    Encoder_Init();

    while (1)
    {
        KeyNum = Key_GetNum();

        if (KeyNum == 1)
        {
            if (RunFlag == 0)
            {
                PID_Init(&AnglePID);
                PID_Init(&SpeedPID);
                RunFlag = 1;
            }
            else
            {
                RunFlag = 0;
            }
        }

        if (fabs(Angle) > 50)
        {
            RunFlag = 0;
        }

        OLED_Clear();
        OLED_Printf(0, 0, OLED_6X8, " Angle ");
        OLED_Printf(0, 8, OLED_6X8, "P:%05.2f", AnglePID.Kp);
        OLED_Printf(0, 16, OLED_6X8, "I:%05.2f", AnglePID.Ki);
        OLED_Printf(0, 24, OLED_6X8, "D:%05.2f", AnglePID.Kd);
        OLED_Printf(0, 32, OLED_6X8, "T:%+05.1f", AnglePID.Target);
        OLED_Printf(0, 40, OLED_6X8, "A:%+05.1f", Angle);
        OLED_Printf(0, 48, OLED_6X8, "O:%+05.0f", AnglePID.Out);

        OLED_Printf(0, 56, OLED_6X8, "GY:%+06d", GY);
        OLED_Printf(60, 56, OLED_6X8, "Offset:%03.1f", AnglePID.OutOffset);

        OLED_Printf(50, 0, OLED_6X8, "Speed");
        OLED_Printf(50, 8, OLED_6X8, "%05.2f", SpeedPID.Kp);
        OLED_Printf(50, 16, OLED_6X8, "%05.2f", SpeedPID.Ki);
        OLED_Printf(50, 24, OLED_6X8, "%05.2f", SpeedPID.Kd);
        OLED_Printf(50, 32, OLED_6X8, "%+05.1f", SpeedPID.Target);
        OLED_Printf(50, 40, OLED_6X8, "%+05.1f", SpeedAve);
        OLED_Printf(50, 48, OLED_6X8, "%+05.0f", SpeedPID.Out);

        OLED_Printf(90, 0, OLED_6X8, "Turn");
        OLED_Printf(90, 8, OLED_6X8, "%05.2f", TurnPID.Kp);
        OLED_Printf(90, 16, OLED_6X8, "%05.2f", TurnPID.Ki);
        OLED_Printf(90, 24, OLED_6X8, "%05.2f", TurnPID.Kd);
        OLED_Printf(90, 32, OLED_6X8, "%+05.1f", TurnPID.Target);
        OLED_Printf(90, 40, OLED_6X8, "%+05.1f", SpeedDif);
        OLED_Printf(90, 48, OLED_6X8, "%+05.0f", TurnPID.Out);

        OLED_Update();

        if (NRF24L01_Receive() == 1)
        {
            uint8_t ID = NRF24L01_RxPacket[0];

            if (ID == 0x00 || 0x01)
            {
                if (ID == 0x01)
                {
                    NRF24L01_TxPacket[0] = 0x02;
                    NRF24L01_TxPacket[1] = PWML;
                    NRF24L01_TxPacket[2] = PWMR;
                    *(float *)&NRF24L01_TxPacket[4] = Angle;
                    *(float *)&NRF24L01_TxPacket[8] = SpeedL;
                    *(float *)&NRF24L01_TxPacket[12] = SpeedR;

                    NRF24L01_Send();
                }
                int8_t LH = NRF24L01_RxPacket[1];
                //			int8_t LV = NRF24L01_RxPacket[2];
                //			int8_t RH = NRF24L01_RxPacket[3];
                int8_t RV = NRF24L01_RxPacket[4];
                Key = NRF24L01_RxPacket[5];

                TurnPID.Target = LH / 25.0;
                SpeedPID.Target = RV / 25.0;
            }

            if (Key == 11)
            {
                if (RunFlag == 0)
                {
                    PID_Init(&AnglePID);
                    PID_Init(&SpeedPID);
                    RunFlag = 1;
                }
                else
                {
                    RunFlag = 0;
                }
            }
        }

        if (BlueSerial_RxFlag == 1)
        {
            char *Tag = strtok(BlueSerial_RxPacket, ",");
            if (strcmp(Tag, "key") == 0)
            {
                char *Name = strtok(NULL, ",");
                char *Action = strtok(NULL, ",");
            }
            else if (strcmp(Tag, "slider") == 0)
            {
                char *Name = strtok(NULL, ",");
                char *Value = strtok(NULL, ",");

                if (strcmp(Name, "AngleKp") == 0)
                {
                    AnglePID.Kp = atof(Value);
                }
                else if (strcmp(Name, "AngleKi") == 0)
                {
                    AnglePID.Ki = atof(Value);
                }
                else if (strcmp(Name, "AngleKd") == 0)
                {
                    AnglePID.Kd = atof(Value);
                }

                else if (strcmp(Name, "SpeedKp") == 0)
                {
                    SpeedPID.Kp = atof(Value);
                }
                else if (strcmp(Name, "SpeedKi") == 0)
                {
                    SpeedPID.Ki = atof(Value);
                }
                else if (strcmp(Name, "SpeedKd") == 0)
                {
                    SpeedPID.Kd = atof(Value);
                }

                else if (strcmp(Name, "TurnKp") == 0)
                {
                    TurnPID.Kp = atof(Value);
                }
                else if (strcmp(Name, "TurnKi") == 0)
                {
                    TurnPID.Ki = atof(Value);
                }
                else if (strcmp(Name, "TurnKd") == 0)
                {
                    TurnPID.Kd = atof(Value);
                }

                else if (strcmp(Name, "Offset") == 0)
                {
                    AnglePID.OutOffset = atof(Value);
                }
            }
            else if (strcmp(Tag, "joystick") == 0)
            {
                int8_t LH = atoi(strtok(NULL, ","));
                int8_t LV = atoi(strtok(NULL, ","));
                int8_t RH = atoi(strtok(NULL, ","));
                int8_t RV = atoi(strtok(NULL, ","));

                TurnPID.Target = LH / 25.0;
                SpeedPID.Target = RV / 25.0;
            }

            BlueSerial_RxFlag = 0;
        }

        BlueSerial_Printf("[plot,%f,%f,%f]", AnglePID.ErrorInt, SpeedPID.ErrorInt, TurnPID.ErrorInt);
    }
}

void TIM1_UP_IRQHandler()
{
    static uint16_t CountPID, CountSpeed;

    if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
    {
        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);

        Key_Tick();

        CountPID++;
        if (CountPID >= 10)
        {
            CountPID = 0;

            MPU_GetData(&AX, &AY, &AZ, &GX, &GY, &GZ);
            GY -= 22;

            AngleACC = -atan2(AX, AZ) * 180.0 / 3.1415926;
            AngleACC -= 0.7;
            AngleGyro = Angle + (2000.0 * (double)GY / 32768.0) * 0.01;

            double a = 0.01;
            Angle = a * AngleACC + (1 - a) * AngleGyro;
        }

        if (RunFlag == 1)
        {
            LED_ON();

            AnglePID.Actual = Angle;
            PID_Update(&AnglePID);
            PWMAve = -AnglePID.Out;

            PWML = PWMAve + PWMDif / 2;
            PWMR = PWMAve - PWMDif / 2;

            Motor_SetSpeed(1, PWML);
            Motor_SetSpeed(2, PWMR);
        }
        else
        {
            LED_OFF();

            Motor_SetSpeed(1, 0);
            Motor_SetSpeed(2, 0);
        }

        CountSpeed++;
        if (CountSpeed >= 50)
        {
            CountSpeed = 0;

            // 编码器值 时间 磁极数量 减速比
            SpeedL = Encoder_Get(1) / 0.05 / 44.0 / 9.27666;
            SpeedR = Encoder_Get(2) / 0.05 / 44.0 / 9.27666;

            SpeedAve = (SpeedL + SpeedR) / 2.0;
            SpeedDif = (SpeedL - SpeedR);

            if (RunFlag == 1)
            {
                SpeedPID.Actual = SpeedAve;
                PID_Update(&SpeedPID);
                AnglePID.Target = SpeedPID.Out;

                TurnPID.Actual = SpeedDif;
                PID_Update(&TurnPID);
                PWMDif = TurnPID.Out;
            }
        }
    }
}
