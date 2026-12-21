#include "dht11.h"
#include "systick.h"

#define DHT11_PORT      GPIOE
#define DHT11_CLK       RCC_APB2Periph_GPIOE
#define DHT11_PIN       GPIO_Pin_6
#define DHT11_OUT_1()   GPIO_SetBits(DHT11_PORT, DHT11_PIN)
#define DHT11_OUT_0()   GPIO_ResetBits(DHT11_PORT, DHT11_PIN)
#define DHT11_READ()    GPIO_ReadInputDataBit(DHT11_PORT, DHT11_PIN)

static void DHT11_Mode(uint8_t output)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = DHT11_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = output ? GPIO_Mode_Out_PP : GPIO_Mode_IPU;
    GPIO_Init(DHT11_PORT, &GPIO_InitStructure);
}

static uint8_t DHT11_WaitLevel(uint8_t level, uint16_t us)
{
    while (DHT11_READ() != level) {
        if (--us == 0) return 1;
        delay_us(1);
    }
    return 0;
}

void DHT11_Init(void)
{
    RCC_APB2PeriphClockCmd(DHT11_CLK, ENABLE);
    DHT11_Mode(1);
    DHT11_OUT_1();
}

static uint8_t DHT11_ReadRaw(DHT11_Data *data)
{
    uint8_t buf[5] = {0};
    uint8_t i, j;

    DHT11_Mode(1);
    DHT11_OUT_0();
    delay_ms(20);
    DHT11_OUT_1();
    delay_us(30);
    DHT11_Mode(0);

    if (DHT11_WaitLevel(0, 100)) return 1;
    if (DHT11_WaitLevel(1, 100)) return 2;
    if (DHT11_WaitLevel(0, 100)) return 3;

    for (j = 0; j < 5; j++) {
        for (i = 0; i < 8; i++) {
            if (DHT11_WaitLevel(1, 100)) return 4;
            delay_us(40);
            buf[j] <<= 1;
            if (DHT11_READ()) buf[j] |= 1;
            if (DHT11_WaitLevel(0, 100)) return 5;
        }
    }

    if (buf[0] + buf[1] + buf[2] + buf[3] != buf[4]) return 6;

    data->humi_int = buf[0];
    data->humi_dec = buf[1];
    data->temp_int = buf[2];
    data->temp_dec = buf[3];
    return 0;
}

uint8_t DHT11_Read(DHT11_Data *data)
{
    uint8_t ret;

    /* 单总线时序严格, 读取期间关中断避免 SysTick 打断 */
    __disable_irq();
    ret = DHT11_ReadRaw(data);
    __enable_irq();
    return ret;
}
