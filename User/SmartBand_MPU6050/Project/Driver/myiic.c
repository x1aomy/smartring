#include "myiic.h"
#include "systick.h"

/* PB6/PB7 推挽输出; 读 SDA 时临时切换为上拉输入 */
static void MyIIC_SDA_Mode(uint8_t input)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin   = MYIIC_SDA_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode  = input ? GPIO_Mode_IPU : GPIO_Mode_Out_PP;
    GPIO_Init(MYIIC_SDA_PORT, &GPIO_InitStructure);
}

void MyIIC_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = MYIIC_SCL_PIN | MYIIC_SDA_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(MYIIC_SCL_PORT, &GPIO_InitStructure);   /* SCL */
    GPIO_Init(MYIIC_SDA_PORT, &GPIO_InitStructure);   /* SDA */

    MYIIC_SCL_H();
    MYIIC_SDA_H();
}

/* 起始信号: SCL 高时 SDA 由高变低 */
void MyIIC_Start(void)
{
    MyIIC_SDA_Mode(0);
    MYIIC_SDA_H();
    MYIIC_SCL_H();
    delay_us(4);
    MYIIC_SDA_L();
    delay_us(4);
    MYIIC_SCL_L();
}

/* 停止信号: SCL 高时 SDA 由低变高 */
void MyIIC_Stop(void)
{
    MyIIC_SDA_Mode(0);
    MYIIC_SCL_L();
    MYIIC_SDA_L();
    delay_us(4);
    MYIIC_SCL_H();
    delay_us(4);
    MYIIC_SDA_H();
}

void MyIIC_Ack(void)
{
    MYIIC_SCL_L();
    MyIIC_SDA_Mode(0);
    MYIIC_SDA_L();
    delay_us(2);
    MYIIC_SCL_H();
    delay_us(2);
    MYIIC_SCL_L();
}

void MyIIC_NoAck(void)
{
    MYIIC_SCL_L();
    MyIIC_SDA_Mode(0);
    MYIIC_SDA_H();
    delay_us(2);
    MYIIC_SCL_H();
    delay_us(2);
    MYIIC_SCL_L();
}

/* 返回 0 = 收到应答, 1 = 无应答(超时) */
uint8_t MyIIC_WaitAck(void)
{
    uint16_t timeout = 0;

    MyIIC_SDA_Mode(1);          /* 释放 SDA, 由上拉电阻拉高 */
    MYIIC_SCL_H();
    delay_us(2);
    while (MYIIC_SDA_READ()) {
        if (++timeout > 250) {
            MYIIC_SCL_L();
            return 1;
        }
        delay_us(2);
    }
    MYIIC_SCL_L();
    return 0;
}

/* 高位先发 */
void MyIIC_SendByte(uint8_t byte)
{
    uint8_t i;

    MyIIC_SDA_Mode(0);
    for (i = 0; i < 8; i++) {
        MYIIC_SCL_L();
        if (byte & 0x80) MYIIC_SDA_H();
        else             MYIIC_SDA_L();
        delay_us(2);
        MYIIC_SCL_H();
        delay_us(2);
        byte <<= 1;
    }
    MYIIC_SCL_L();
}

uint8_t MyIIC_ReadByte(void)
{
    uint8_t i;
    uint8_t data = 0;

    MyIIC_SDA_Mode(1);
    for (i = 0; i < 8; i++) {
        data <<= 1;
        MYIIC_SCL_L();
        delay_us(2);
        MYIIC_SCL_H();
        delay_us(2);
        if (MYIIC_SDA_READ()) data |= 0x01;
    }
    MYIIC_SCL_L();
    return data;
}
