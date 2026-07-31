#ifndef __Serial_h__
#define __Serial_h__

extern uint16_t RXData;

#include <stdio.h>


void Serial_Init(void);
void Send_Byte(uint8_t Byte);
void Send_Array(uint32_t *Array);
void Send_String(char *String);
void Send_Number(uint16_t Number,uint32_t Length);
uint16_t RX_GetFlag(void);
void Serial_Printf(char *format, ...);

#endif
