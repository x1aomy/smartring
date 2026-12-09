#include "bsp_beep.h"
#include "bsp_tick.h"

static uint32_t s_beep_start = 0U;
static uint32_t s_beep_ms    = 0U;
static uint8_t  s_beeping    = 0U;

void BEEP_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_8;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    BEEP_Off();
}

void BEEP_On(void)
{
    GPIO_SetBits(GPIOA, GPIO_Pin_8);
}

void BEEP_Off(void)
{
    GPIO_ResetBits(GPIOA, GPIO_Pin_8);
}

void BEEP_ShortBeep(uint32_t ms)
{
    if (ms == 0U) {
        BEEP_Off();
        s_beeping = 0U;
        return;
    }

    s_beep_start = Tick_GetMs();
    s_beep_ms    = ms;
    s_beeping    = 1U;
    BEEP_On();
}

void BEEP_Task(void)
{
    if (s_beeping != 0U) {
        if ((uint32_t)(Tick_GetMs() - s_beep_start) >= s_beep_ms) {
            BEEP_Off();
            s_beeping = 0U;
        }
    }
}
