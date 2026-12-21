#ifndef __SYSTICK_H
#define __SYSTICK_H

#include "stm32f10x.h"

void delay_init(void);
void delay_us(uint32_t nus);
void delay_ms(uint16_t nms);

/* SysTick 1ms 中断服务程序调用 */
void Systick_IncTick(void);
uint32_t Systick_GetMs(void);

#endif
