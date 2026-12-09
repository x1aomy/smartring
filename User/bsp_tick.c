#include "bsp_tick.h"

static uint32_t s_cycles_per_ms = 1U;

void Tick_Init(void)
{
    s_cycles_per_ms = SystemCoreClock / 1000U;

    /* Enable DWT cycle counter (Cortex-M3). No interrupt is used. */
    CoreDebug->DEMCR |= (1UL << 24);            /* TRCENA */
    DWT->CYCCNT = 0;
    DWT->CTRL |= (1UL << 0);                    /* CYCCNTENA */
}

uint32_t Tick_GetMs(void)
{
    return DWT->CYCCNT / s_cycles_per_ms;
}
