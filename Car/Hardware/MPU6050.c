#include "stm32f10x.h"                  // Device header
#include "I2C.h"
#include "MPU6050_Reg.h"

void MPU_WReg(uint8_t RegAddress,uint8_t Data)
{
	IIC_Start();
	IIC_SendByte(0xD0);
	if(IIC_ReceiveACK() == 1){IIC_Stop(); return;}
	IIC_SendByte(RegAddress);
	if(IIC_ReceiveACK() == 1){IIC_Stop(); return;}
	IIC_SendByte(Data);
	if(IIC_ReceiveACK() == 1){IIC_Stop(); return;}
	IIC_Stop();
}

uint8_t MPU_RReg(uint8_t RegAddress)
{
	uint8_t Data;
	
	IIC_Start();
	IIC_SendByte(0xD0);
	if(IIC_ReceiveACK() == 1){IIC_Stop(); return 0xFF;}
	IIC_SendByte(RegAddress);
	if(IIC_ReceiveACK() == 1){IIC_Stop(); return 0xFF;}
	
	IIC_Start();
	IIC_SendByte(0xD1);
	if(IIC_ReceiveACK() == 1){IIC_Stop(); return 0xFF;}
	Data = IIC_ReceiveByte();
	IIC_SendACK(1);
	IIC_Stop();
	
	return Data;
}

void MPU_RRegs(uint8_t RegAddress,uint8_t *Data,uint8_t Count)
{
	uint8_t i;
	
	IIC_Start();
	IIC_SendByte(0xD0);
	if(IIC_ReceiveACK() == 1){IIC_Stop(); return;}
	IIC_SendByte(RegAddress);
	if(IIC_ReceiveACK() == 1){IIC_Stop(); return;}
	
	IIC_Start();
	IIC_SendByte(0xD1);
	if(IIC_ReceiveACK() == 1){IIC_Stop(); return;}
	for(i = 0;i < Count;i++)
	{
		Data[i] = IIC_ReceiveByte(); 
		if(i < Count - 1)
		{
			IIC_SendACK(0);
		}
		else
		{
			IIC_SendACK(1);
		}
		
	}
		

	IIC_Stop();
}

void MPU_Init()
{
	IIC_Init();
	MPU_WReg(PWR_MGMT_1,0x01);
	MPU_WReg(PWR_MGMT_2,0x00);
	MPU_WReg(SMPLRT_DIV,0x07);
	MPU_WReg(CONFIG,0x00);
	MPU_WReg(GYRO_CONFIG,0x18);
	MPU_WReg(ACCEL_CONFIG,0x18);
}

// void MPU_GetData(int16_t *AX,int16_t *AY,int16_t *AZ,int16_t *GX,int16_t *GY,int16_t *GZ)
// {
// 	uint8_t DataH,DataL;
	
// 	DataH = MPU_RReg(ACCEL_XOUT_H);
// 	DataL = MPU_RReg(ACCEL_XOUT_L);
// 	*AX = (DataH<<8) | DataL;
	
// 	DataH = MPU_RReg(ACCEL_YOUT_H);
// 	DataL = MPU_RReg(ACCEL_YOUT_L);
// 	*AY = (DataH<<8) | DataL;
	
// 	DataH = MPU_RReg(ACCEL_ZOUT_H);
// 	DataL = MPU_RReg(ACCEL_ZOUT_L);
// 	*AZ = (DataH<<8) | DataL;
	
// 	DataH = MPU_RReg(GYRO_XOUT_H);
// 	DataL = MPU_RReg(GYRO_XOUT_L);
// 	*GX = (DataH<<8) | DataL;
	
// 	DataH = MPU_RReg(GYRO_YOUT_H);
// 	DataL = MPU_RReg(GYRO_YOUT_L);
// 	*GY = (DataH<<8) | DataL;
	
// 	DataH = MPU_RReg(GYRO_ZOUT_H);
// 	DataL = MPU_RReg(GYRO_ZOUT_L);
// 	*GZ = (DataH<<8) | DataL;
// }

void MPU_GetData(int16_t *AX,int16_t *AY,int16_t *AZ,int16_t *GX,int16_t *GY,int16_t *GZ)
{
	uint8_t Data[14];
	
	MPU_RRegs(ACCEL_XOUT_H,Data,14);

	*AX = (Data[0] << 8) | Data[1];
	*AY = (Data[2] << 8) | Data[3];
	*AZ = (Data[4] << 8) | Data[5];
	
	*GX = (Data[8] << 8) | Data[9];
	*GY = (Data[10] << 8) | Data[11];
	*GZ = (Data[12] << 8) | Data[13];
}
