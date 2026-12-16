#include "dht11.h"
#include "stm32f10x_regs.h"
#include "delay.h"

#define DHT11_PORT      GPIOE
#define DHT11_PIN       (1UL << 6)
#define DHT11_CRL_SHIFT 24UL
#define DHT11_LEVEL()   (((DHT11_PORT->IDR & DHT11_PIN) != 0UL) ? 1U : 0U)

static void dht11_output(void)
{
    DHT11_PORT->CRL = (DHT11_PORT->CRL & ~(0xFUL << DHT11_CRL_SHIFT)) |
                      ((GPIO_CNF_OUTPUT_OD | GPIO_MODE_OUT50) << DHT11_CRL_SHIFT);
}

static void dht11_release(void)
{
    DHT11_PORT->BSRR = DHT11_PIN;
    DHT11_PORT->CRL = (DHT11_PORT->CRL & ~(0xFUL << DHT11_CRL_SHIFT)) |
                      ((GPIO_CNF_INPUT_PULL | GPIO_MODE_INPUT) << DHT11_CRL_SHIFT);
}

static uint8_t dht11_wait(uint8_t level, uint32_t timeout_us)
{
    uint32_t start = micros_now();

    while (DHT11_LEVEL() != level)
    {
        if (elapsed_us(start) >= timeout_us)
        {
            return 0U;
        }
    }
    return 1U;
}

DHT11_Status DHT11_Read(DHT11_Data *data)
{
    uint8_t bytes[5] = {0U};
    uint8_t byte_index;
    uint8_t bit_index;
    uint32_t high_start;

    if (data == 0)
    {
        return DHT11_ERR_NO_RESPONSE;
    }

    dht11_release();
    delay_us(100U);

    dht11_output();
    DHT11_PORT->BRR = DHT11_PIN;
    delay_us(20000U);

    dht11_release();
    delay_us(30U);

    if (dht11_wait(0U, 200U) == 0U)
    {
        return DHT11_ERR_NO_RESPONSE;
    }
    if (dht11_wait(1U, 200U) == 0U)
    {
        return DHT11_ERR_NO_RESPONSE;
    }
    if (dht11_wait(0U, 200U) == 0U)
    {
        return DHT11_ERR_NO_RESPONSE;
    }

    for (byte_index = 0U; byte_index < 5U; byte_index++)
    {
        for (bit_index = 0U; bit_index < 8U; bit_index++)
        {
            if (dht11_wait(1U, 100U) == 0U)
            {
                return DHT11_ERR_TIMEOUT;
            }
            high_start = micros_now();
            if (dht11_wait(0U, 100U) == 0U)
            {
                return DHT11_ERR_TIMEOUT;
            }
            bytes[byte_index] = (uint8_t)((bytes[byte_index] << 1) |
                                          (elapsed_us(high_start) > 40U ? 1U : 0U));
        }
    }

    if ((uint8_t)(bytes[0] + bytes[1] + bytes[2] + bytes[3]) != bytes[4])
    {
        return DHT11_ERR_CHECKSUM;
    }

    data->humidity_int = bytes[0];
    data->humidity_dec = bytes[1];
    data->temp_int = bytes[2];
    data->temp_dec = bytes[3];
    return DHT11_OK;
}
