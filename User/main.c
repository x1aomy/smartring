#include "stm32f10x_regs.h"
#include "system.h"
#include "delay.h"
#include "dht11.h"
#include "usart1.h"

int main(void)
{
    DHT11_Data data;
    DHT11_Status status;

    system_clock_init();
    delay_init();
    usart1_init(115200UL);
    delay_ms(1000U);
    usart1_puts("DHT11 PE6 test\r\n");

    while (1)
    {
        status = DHT11_Read(&data);
        if (status == DHT11_OK)
        {
            usart1_puts("Temp: ");
            usart1_put_u8(data.temp_int);
            usart1_putc('.');
            usart1_put_u8(data.temp_dec);
            usart1_puts(" C, Humi: ");
            usart1_put_u8(data.humidity_int);
            usart1_putc('.');
            usart1_put_u8(data.humidity_dec);
            usart1_puts(" %\r\n");
        }
        else
        {
            usart1_puts("DHT11 error: ");
            usart1_put_u8((uint8_t)status);
            usart1_puts("\r\n");
        }
        delay_ms(1000U);
    }
}
