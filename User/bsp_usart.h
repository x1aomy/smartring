#ifndef __BSP_USART_H
#define __BSP_USART_H

#include "stm32f10x.h"

/* 野火指南者：USART1 = PA9(TX) / PA10(RX)，板载 CH340G 转 USB-COM */
#define USART1_BAUD         115200U

/* 初始化串口反馈（中断接收，环形缓冲） */
void USART1_Feedback_Init(void);

/* 主循环调用：解析整行命令 + 周期上报 */
void USART1_Feedback_Process(void);

/* 在 stm32f10x_it.c 的 USART1_IRQHandler 中调用 */
void USART1_RX_ISR(void);

#endif /* __BSP_USART_H */
