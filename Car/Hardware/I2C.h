#ifndef __I2C_h__
#define __I2C_h__

void IIC_Init(void);
void IIC_Start(void);
void IIC_Stop(void);
void IIC_SendByte(uint8_t Byte);
uint8_t IIC_ReceiveByte(void);
void IIC_SendACK(uint8_t ACK);
uint8_t IIC_ReceiveACK(void);

#endif
