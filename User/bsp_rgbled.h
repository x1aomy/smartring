#ifndef __BSP_RGBLED_H
#define __BSP_RGBLED_H

#include "stm32f10x.h"

/* Schematic "野火_指南者原理图_2020-05-06":
   PB5 --470R--> LED R
   PB0 --330R--> LED G
   PB1 --100R--> LED B
   LED common anode -> 3V3, so LOW level turns a channel ON. */
#define RGB_PIN_R   GPIO_Pin_5
#define RGB_PIN_G   GPIO_Pin_0
#define RGB_PIN_B   GPIO_Pin_1
#define RGB_PORT    GPIOB

#define COLOR_R     (1U << 0)
#define COLOR_G     (1U << 1)
#define COLOR_B     (1U << 2)
#define COLOR_CYAN  (COLOR_G | COLOR_B)   /* green + blue  */
#define COLOR_MAGENTA (COLOR_R | COLOR_B) /* red + blue    */
#define COLOR_YELLOW  (COLOR_R | COLOR_G) /* red + green   */
#define COLOR_WHITE   (COLOR_R | COLOR_G | COLOR_B)

void RGBLED_Init(void);
void RGBLED_SetColor(uint8_t color_mask);   /* mask of COLOR_x bits; 0 = all off */

#endif /* __BSP_RGBLED_H */
