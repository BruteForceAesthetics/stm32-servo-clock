#ifndef __SERVOCTRL_H
#define __SERVOCTRL_H

void ServoCtrl_Init(void);//初始化函数
uint16_t ServoCtrlAngle(uint8_t Angle);//计算角度
void ServoCtrl(uint8_t Num, uint8_t Angle);//舵机1_0号位 Num第几个舵机 Angle旋转的角度

#endif
