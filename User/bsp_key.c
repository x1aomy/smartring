#include "bsp_key.h"
#include "bsp_tick.h"

#define KEY_DEBOUNCE_MS  20U

typedef struct {
    GPIO_TypeDef *port;
    uint16_t      pin;
    uint8_t       stable;       /* debounced level */
    uint8_t       last_raw;
    uint32_t      last_change;
} key_state_t;

static key_state_t s_keys[2] = {
    { GPIOA, GPIO_Pin_0,  0U, 0U, 0U },   /* KEY1 */
    { GPIOC, GPIO_Pin_13, 0U, 0U, 0U }    /* KEY2 */
};

void KEY_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC, ENABLE);

    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IPD;  /* board has external pull-down too */
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
    GPIO_Init(GPIOC, &GPIO_InitStructure);
}

uint8_t KEY_GetPress(void)
{
    uint8_t  event = 0U;
    uint8_t  i;
    uint32_t now = Tick_GetMs();

    for (i = 0U; i < 2U; i++) {
        uint8_t raw = (GPIO_ReadInputDataBit(s_keys[i].port, s_keys[i].pin) != 0U) ? 1U : 0U;

        if (raw != s_keys[i].last_raw) {
            s_keys[i].last_raw   = raw;
            s_keys[i].last_change = now;
        }

        if ((uint32_t)(now - s_keys[i].last_change) >= KEY_DEBOUNCE_MS) {
            if (raw != s_keys[i].stable) {
                s_keys[i].stable = raw;
                if (raw == 1U) {                       /* pressed = high on this board */
                    event |= (i == 0U) ? KEY1_PRESSED : KEY2_PRESSED;
                }
            }
        }
    }

    return event;
}
