/* Fire "Zhizhe" (STM32F103VET6) RGB LED + rhythm demo
 *
 * Pin mapping taken from 野火_指南者原理图_2020-05-06:
 *   LED R : PB5 (active LOW, common anode)
 *   LED G : PB0 (active LOW)
 *   LED B : PB1 (active LOW)
 *   KEY1  : PA0 (active HIGH)
 *   KEY2  : PC13 (active HIGH)
 *   BEEP  : PA8 (active HIGH)
 *
 * Behaviour:
 *   K1: first press starts mode 1 (green); each further press switches
 *       to the next of 7 colour/rhythm modes.
 *   K2: one short 200 ms beep per press (re-triggerable).
 */
#include "stm32f10x.h"
#include "bsp_tick.h"
#include "bsp_rgbled.h"
#include "bsp_key.h"
#include "bsp_beep.h"
#include "bsp_rhythm.h"

#define BEEP_SHORT_MS  200U

int main(void)
{
    uint8_t keys;

    Tick_Init();
    RGBLED_Init();
    KEY_Init();
    BEEP_Init();
    Rhythm_Init();

    while (1) {
        keys = KEY_GetPress();

        if (keys & KEY1_PRESSED) {
            Rhythm_NextMode();
        }

        if (keys & KEY2_PRESSED) {
            BEEP_ShortBeep(BEEP_SHORT_MS);
        }

        Rhythm_Task();
        BEEP_Task();
    }
}
