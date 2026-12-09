#ifndef __BSP_KEY_H
#define __BSP_KEY_H

#include "stm32f10x.h"

/* Schematic: KEY1 -> PA0, KEY2 -> PC13, pressed = high level.
   Each call of KEY_GetPress() returns the keys that have just been
   pressed (rising edge, 20 ms software debounce). */
#define KEY1_PRESSED   (1U << 0)
#define KEY2_PRESSED   (1U << 1)

void    KEY_Init(void);
uint8_t KEY_GetPress(void);

#endif /* __BSP_KEY_H */
