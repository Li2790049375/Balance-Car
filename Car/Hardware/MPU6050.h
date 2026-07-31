#ifndef __MPU6050_h__
#define __MPU6050_h__

void MPU_Init(void);
void MPU_WReg(uint8_t RegAddress,uint8_t Data);
uint8_t MPU_RReg(uint8_t RegAddress);
void MPU_GetData(int16_t *AX,int16_t *AY,int16_t *AZ,int16_t *GX,int16_t *GY,int16_t *GZ);

#endif
