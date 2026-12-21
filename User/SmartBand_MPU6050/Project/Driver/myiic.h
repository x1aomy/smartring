#ifndef __MYIIC_H
#define __MYIIC_H

#include "stm32f10x.h"

/* ============================================================
 * 模拟 IIC (软件 I2C)
 *   SCL -> PB6
 *   SDA -> PB7
 * 说明: 硬件 IIC(I2C1) 被 EEPROM 占用, 这里完全用普通 GPIO
 *       模拟 IIC 时序, 不使用任何硬件 I2C 外设。
 *       PB6/PB7 板上有 4.7K 上拉到 3V3 (见原理图第2页),
 *       因此 SDA 读电平时切换为输入上拉即可。
 * ============================================================ */
#define MYIIC_SCL_PORT   GPIOB
#define MYIIC_SCL_PIN    GPIO_Pin_6
#define MYIIC_SDA_PORT   GPIOB
#define MYIIC_SDA_PIN    GPIO_Pin_7

#define MYIIC_SCL_H()    GPIO_SetBits(MYIIC_SCL_PORT, MYIIC_SCL_PIN)
#define MYIIC_SCL_L()    GPIO_ResetBits(MYIIC_SCL_PORT, MYIIC_SCL_PIN)
#define MYIIC_SDA_H()    GPIO_SetBits(MYIIC_SDA_PORT, MYIIC_SDA_PIN)
#define MYIIC_SDA_L()    GPIO_ResetBits(MYIIC_SDA_PORT, MYIIC_SDA_PIN)
#define MYIIC_SDA_READ() GPIO_ReadInputDataBit(MYIIC_SDA_PORT, MYIIC_SDA_PIN)

void  MyIIC_Init(void);
void  MyIIC_Start(void);
void  MyIIC_Stop(void);
void  MyIIC_Ack(void);
void  MyIIC_NoAck(void);
uint8_t MyIIC_WaitAck(void);
void  MyIIC_SendByte(uint8_t byte);
uint8_t MyIIC_ReadByte(void);

#endif
