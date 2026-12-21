#ifndef __PEDOMETER_H
#define __PEDOMETER_H

#include "stm32f10x.h"
#include "mpu6050.h"

void     Pedometer_Init(void);
/* 采样一次加速度并更新计步状态; 返回当前步数 */
uint32_t Pedometer_Update(MPU6050_Data *acc);
uint32_t Pedometer_GetSteps(void);
void     Pedometer_Reset(void);

/* 调试/展示用: 上一次采样得到的合向量(mg, 1g=1000) */
uint16_t Pedometer_GetMagnitude(void);

#endif
