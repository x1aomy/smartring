#ifndef __BSP_TICK_H
#define __BSP_TICK_H

#include "stm32f10x.h"

/* Millisecond tick based on the Cortex-M3 DWT cycle counter.
   This avoids conflicts with the SysTick_Handler used by other BSP files. */
void     Tick_Init(void);
uint32_t Tick_GetMs(void);

#endif /* __BSP_TICK_H */
