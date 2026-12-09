#include "bsp_rgbled.h"

void RGBLED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitStructure.GPIO_Pin = RGB_PIN_R | RGB_PIN_G | RGB_PIN_B;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(RGB_PORT, &GPIO_InitStructure);

    /* Common anode: high level = OFF */
    RGBLED_SetColor(0);
}

void RGBLED_SetColor(uint8_t color_mask)
{
    /* Turn every channel off first, then pull the selected ones low. */
    GPIO_SetBits(RGB_PORT, RGB_PIN_R | RGB_PIN_G | RGB_PIN_B);

    if (color_mask & COLOR_R) {
        GPIO_ResetBits(RGB_PORT, RGB_PIN_R);
    }
    if (color_mask & COLOR_G) {
        GPIO_ResetBits(RGB_PORT, RGB_PIN_G);
    }
    if (color_mask & COLOR_B) {
        GPIO_ResetBits(RGB_PORT, RGB_PIN_B);
    }
}
