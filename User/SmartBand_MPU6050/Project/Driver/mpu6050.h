#ifndef __MPU6050_H
#define __MPU6050_H

#include "stm32f10x.h"

/* MPU6050 寄存器地址(常用) */
#define MPU6050_SMPLRT_DIV   0x19
#define MPU6050_CONFIG       0x1A
#define MPU6050_GYRO_CONFIG  0x1B
#define MPU6050_ACCEL_CONFIG 0x1C
#define MPU6050_ACCEL_XOUT_H 0x3B
#define MPU6050_PWR_MGMT_1   0x6B
#define MPU6050_WHO_AM_I     0x75

/* 7 位从机地址 0x68, AD0 接低; 左移 1 位后: 写 0xD0, 读 0xD1 */
#define MPU6050_ADDR_WRITE   0xD0
#define MPU6050_ADDR_READ    0xD1

typedef struct {
    int16_t ax;
    int16_t ay;
    int16_t az;
    int16_t gx;
    int16_t gy;
    int16_t gz;
    int16_t temp;
} MPU6050_Data;

uint8_t MPU6050_Init(void);              /* 返回 0 = 初始化成功(WHO_AM_I 正确) */
void    MPU6050_ReadAccel(MPU6050_Data *data);
void    MPU6050_ReadAll(MPU6050_Data *data);

#endif
