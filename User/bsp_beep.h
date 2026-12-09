#ifndef __BSP_BEEP_H
#define __BSP_BEEP_H

#include "stm32f10x.h"

/* Schematic: PA8 -> R19 1K -> Q4(S8050) -> BEEP1 -> 3V3.
   PA8 high level turns the buzzer ON. */
void BEEP_Init(void);
void BEEP_On(void);
void BEEP_Off(void);

/* Non-blocking one-shot beep. Call BEEP_Task() in the main loop. */
void BEEP_ShortBeep(uint32_t ms);
void BEEP_Task(void);

#endif /* __BSP_BEEP_H */
