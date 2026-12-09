#ifndef __BSP_RHYTHM_H
#define __BSP_RHYTHM_H

#include "stm32f10x.h"

/* Seven colour/rhythm modes. K1 selects the next mode. */
void Rhythm_Init(void);
void Rhythm_NextMode(void);
void Rhythm_Task(void);
uint8_t Rhythm_GetMode(void);   /* 0..6, valid after Rhythm_NextMode() */

#endif /* __BSP_RHYTHM_H */
