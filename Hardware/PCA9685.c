#include "stm32f10x.h"                  // Device header
#include "MyI2C.h"
#include "MyI2C_2.h"

#define PCA9685_ADDRESS	0x80

void PCA9685_WriteReg(uint8_t RegAddress, uint8_t Data)
{
	MyI2C_Start();
	MyI2C_SendByte(PCA9685_ADDRESS);
	MyI2C_ReceiveAck();
	MyI2C_SendByte(RegAddress);
	MyI2C_ReceiveAck();
	MyI2C_SendByte(Data);
	MyI2C_ReceiveAck();
	MyI2C_Stop();
}

uint8_t PCA9685_ReadReg(uint8_t RegAddress)
{
	uint8_t Data;
	
	MyI2C_Start();
	MyI2C_SendByte(PCA9685_ADDRESS);
	MyI2C_ReceiveAck();
	MyI2C_SendByte(RegAddress);
	MyI2C_ReceiveAck();
	
	MyI2C_Start();
	MyI2C_SendByte(PCA9685_ADDRESS | 0x01);
	MyI2C_ReceiveAck();
	Data = MyI2C_ReceiveByte();
	MyI2C_SendAck(1);
	MyI2C_Stop();
	
	return Data; 
}

void PCA9685_Init(void)
{
	MyI2C_Init();
}





//2
//2
void PCA9685_2_WriteReg(uint8_t RegAddress, uint8_t Data)
{
	MyI2C2_Start();
	MyI2C2_SendByte(PCA9685_ADDRESS);
	MyI2C2_ReceiveAck();
	MyI2C2_SendByte(RegAddress);
	MyI2C2_ReceiveAck();
	MyI2C2_SendByte(Data);
	MyI2C2_ReceiveAck();
	MyI2C2_Stop();
}

uint8_t PCA9685_2_ReadReg(uint8_t RegAddress)
{
	uint8_t Data;
	
	MyI2C2_Start();
	MyI2C2_SendByte(PCA9685_ADDRESS);
	MyI2C2_ReceiveAck();
	MyI2C2_SendByte(RegAddress);
	MyI2C2_ReceiveAck();
	
	MyI2C2_Start();
	MyI2C2_SendByte(PCA9685_ADDRESS | 0x01);
	MyI2C2_ReceiveAck();
	Data = MyI2C2_ReceiveByte();
	MyI2C2_SendAck(1);
	MyI2C2_Stop();
	
	return Data; 
}

void PCA9685_2_Init(void)
{
	MyI2C2_Init();
}
