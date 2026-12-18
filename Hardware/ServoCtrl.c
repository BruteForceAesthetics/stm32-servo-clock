#include "stm32f10x.h"                  // Device header
#include "PCA9685.h"
#include "Delay.h"

void ServoCtrl_Init(void)//初始化函数
{
	PCA9685_Init();
	PCA9685_WriteReg(0x00,0x10);
	PCA9685_WriteReg(0xFE,121);
	PCA9685_WriteReg(0x01,0x04);
	PCA9685_WriteReg(0x00,0x00);
	Delay_ms(1);
	for(uint8_t i=0;i<16;i++) //打开所以ON
	{
		PCA9685_WriteReg(0x06 + i * 4,0x00);
		PCA9685_WriteReg(0x07 + i * 4,0x00);
	}

	PCA9685_2_Init();
	PCA9685_2_WriteReg(0x00,0x10);
	PCA9685_2_WriteReg(0xFE,121);
	PCA9685_2_WriteReg(0x01,0x04);
	PCA9685_2_WriteReg(0x00,0x00);
	Delay_ms(1);
		for(uint8_t i=0;i<16;i++)
	{
		PCA9685_2_WriteReg(0x06 + i * 4,0x00);
		PCA9685_2_WriteReg(0x07 + i * 4,0x00);
	}
}

uint16_t ServoCtrlAngle(uint8_t Angle)//计算角度
{
    float Pulse_us;
    if (Angle > 180)
    {
        Angle = 180;
    }
		//因为无符号数Angle不可能小于0
    // 0～180° 对应 500～2500 μs
    Pulse_us = 500.0f + Angle / 180.0f * 2000.0f;
    // PWM 约 50 Hz，转换为计数值并四舍五入
    return (uint16_t)(Pulse_us * 4096.0f / 20000.0f + 0.5f);
}

void ServoCtrl(uint8_t Num, uint8_t Angle)//舵机1_0号位 Num第几个舵机 Angle旋转的角度
{
	if(Num == 0)
	{
		Num = 1;
	}
	Num -= 1;
	if(Num<16)
	{
		uint16_t count = ServoCtrlAngle(Angle);
		PCA9685_WriteReg(0x08 + 4 * Num, count & 0xFF);
		PCA9685_WriteReg(0x09 + 4 * Num, (count >> 8 ) & 0x0F);
	}
	else
	{
		Num -= 16;
		uint16_t count = ServoCtrlAngle(Angle);
		PCA9685_2_WriteReg(0x08 + 4 * Num, count & 0xFF);
		PCA9685_2_WriteReg(0x09 + 4 * Num, (count >> 8 ) & 0x0F);
	}
}
