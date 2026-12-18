#include "stm32f10x.h"                  // Device header
#include "ServoCtrl.h"
#include "Delay.h"

static const uint8_t offset[4] = {0, 16, 7, 23};//考虑电源负载，两块pca分别控制时钟十位分钟十位和时钟个位分钟个位。数组内存放偏移量
static const uint8_t digitTable[10][7] = {// 右上竖的为1    
1,1,1,1,1,1,0,
1,1,0,0,0,0,0,
1,0,1,1,0,1,1,
1,1,1,0,0,1,1,
1,1,0,0,1,0,1,
0,1,1,0,1,1,1,
0,1,1,1,1,1,1,
1,1,0,0,0,1,0,
1,1,1,1,1,1,1,
1,1,1,0,1,1,1};//显示数字时舵机的状态
static uint8_t offAngle[4][7] = {10, 85, 85, 85, 85, 85, 85, 
																10, 85, 85, 85, 85, 85, 85,
																10, 85, 85, 85, 85, 85, 85,
																10, 85, 85, 85, 85, 85, 85,}; //每个舵机开的角度

static uint8_t onAngle[4][7] = {85, 10, 10, 10, 10, 10, 10,
																 85, 10, 10, 10, 10, 10, 10,
																 85, 10, 10, 10, 10, 10, 10,
																 85, 10, 10, 10, 10, 10, 10};//每个舵机关的角度
  
static const uint8_t needAvoid[10][10] ={ //机械数字中间会冲突，1为需要避让的数字
    /* 新数字：0  1  2  3  4  5  6  7  8  9 */
    /* 旧0 */ 0, 0, 1, 1, 1, 1, 1, 0, 1, 1,
    /* 旧1 */ 0, 0, 1, 1, 1, 1, 1, 0, 1, 1,
    /* 旧2 */ 1, 1, 0, 0, 0, 0, 0, 1, 0, 0,
    /* 旧3 */ 1, 1, 0, 0, 0, 0, 0, 1, 0, 0,
    /* 旧4 */ 1, 1, 0, 0, 0, 0, 0, 1, 0, 0,
    /* 旧5 */ 1, 1, 0, 0, 0, 0, 0, 1, 0, 0,
    /* 旧6 */ 1, 1, 0, 0, 0, 0, 0, 1, 0, 0,
    /* 旧7 */ 0, 0, 1, 1, 1, 1, 1, 0, 1, 1,
    /* 旧8 */ 1, 1, 0, 0, 0, 0, 0, 1, 0, 0,
    /* 旧9 */ 1, 1, 0, 0, 0, 0, 0, 1, 0, 0};

static int8_t Last_Num[4] ={0};

void NumCtrl_Init(void) //初始化，舵机全部关，后设为0
{
	ServoCtrl_Init();
	for(uint8_t i = 0; i < 4 ;i++)
	{
		for(uint8_t j = 0; j < 7; j++)
		{
			ServoCtrl(offset[i] + j + 1, offAngle[i][j]);
			Delay_ms(100);
		}
	}
	for (uint8_t i = 0; i < 4; i++)
{
    for (uint8_t j = 0; j < 6; j++)
    {
        ServoCtrl(offset[i] + j + 1, onAngle[i][j]);
    }
}
Delay_ms(300);
}

//第一块pca控制1和3 第二块pca控制2和4
// 0 8 : 0 1
// 1 2   3 4

void NumCtrl(uint8_t No_Num,uint8_t Num)
{
	if (No_Num < 1 || No_Num > 4 || Num > 9)
    {
        return;
    }
	if (Last_Num[No_Num - 1] == Num)
		{
			return;
		}
	if(needAvoid[Last_Num[No_Num - 1]][Num])
	{
		ServoCtrl(offset[No_Num-1]+1, offAngle[No_Num-1][0]);
		ServoCtrl(offset[No_Num-1]+5, offAngle[No_Num-1][4]);
		Delay_ms(300);
	}
	for(int8_t seg = 6; seg >= 0; seg--)
	{
		uint8_t Angle;
		if(digitTable[Num][seg])
		{
			Angle = onAngle[No_Num-1][seg];
		}
		else
		{
			Angle = offAngle[No_Num-1][seg];
		}
		ServoCtrl(offset[No_Num-1]+seg+1,Angle);
		if(seg == 6)
		{
			Delay_ms(300);
		}
	}
	Delay_ms(300);
	Last_Num[No_Num - 1] = Num;
}
