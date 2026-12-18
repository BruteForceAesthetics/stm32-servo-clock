#ifndef __PCA9685_H
#define __PCA9685_H

void PCA9685_WriteReg(uint8_t RegAddress, uint8_t Data);
uint8_t PCA9685_ReadReg(uint8_t RegAddress);
void PCA9685_Init(void);


//2
void PCA9685_2_WriteReg(uint8_t RegAddress, uint8_t Data);
uint8_t PCA9685_2_ReadReg(uint8_t RegAddress);
void PCA9685_2_Init(void);
#endif
