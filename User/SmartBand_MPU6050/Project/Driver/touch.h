#ifndef __TOUCH_H
#define __TOUCH_H

#include "stm32f10x.h"

/*
 * 指南者 WF3.2 LCD 配套电阻触摸(XPT2046)引脚, 见原理图第 5 页 JP8:
 *   DCLK -> PE0,  DIN(MOSI) -> PE2,  DOUT(MISO) -> PE3,
 *   CS#  -> PD13, PENIRQ    -> PE4
 */
void TP_Init(void);
uint8_t TP_PenDown(void);
uint16_t TP_ReadX(void);
uint16_t TP_ReadY(void);

#endif
