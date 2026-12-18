#include "stm32f10x.h"   // Device header
#include "Delay.h"
#include "OLED.h"
#include "MyI2C.h"
#include "PCA9685.h"
#include "MyI2C_2.h"
#include "ServoCtrl.h"
#include "NumCtrl.h"
#include "Key.h"
#include "Buzzer.h"
#include "Encoder.h"
#include "TimeBase.h"


uint8_t ChangeHour(uint32_t now)
{
	return ((now / 3600) % 24);
}

uint8_t ChangeMin(uint32_t now)
{
	return ((now / 60) % 60);
}

uint8_t ChangeSen(uint32_t now)
{
	return now % 60;
}

int main(void)
{
	OLED_Init();
	OLED_Print_Comeon();
	TimeBase_Init();
	NumCtrl_Init();
	Key_Init();
	Buzzer_Init();
	Encoder_Init();
	uint32_t now = 0;
	uint32_t last = 0;
	while(1)
	{
		uint32_t seconds = Time_GetMs() / 1000;
		now += (Encoder_Get() * 60);
		now = now + seconds - last;
		last = seconds;
		NumCtrl(1, ChangeHour(now) / 10);
		NumCtrl(2, ChangeHour(now) % 10);
		NumCtrl(3, ChangeMin(now) / 10);
		NumCtrl(4, ChangeMin(now) % 10);
		OLED_ShowNum(4, 1, ChangeHour(now) / 10 , 1);
		OLED_ShowNum(4, 2, ChangeHour(now) % 10, 1);
		OLED_ShowNum(4, 3, ChangeMin(now) / 10, 1);
		OLED_ShowNum(4, 4, ChangeMin(now) % 10, 1);
	}
}
