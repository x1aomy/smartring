#include "touch.h"
#include "systick.h"

/* XPT2046 引脚定义 */
#define TP_CS_PORT      GPIOD
#define TP_CS_PIN       GPIO_Pin_13
#define TP_CLK_PORT     GPIOE
#define TP_CLK_PIN      GPIO_Pin_0
#define TP_DIN_PORT     GPIOE
#define TP_DIN_PIN      GPIO_Pin_2
#define TP_DOUT_PORT    GPIOE
#define TP_DOUT_PIN     GPIO_Pin_3
#define TP_IRQ_PORT     GPIOE
#define TP_IRQ_PIN      GPIO_Pin_4

#define TP_CS_0()       GPIO_ResetBits(TP_CS_PORT, TP_CS_PIN)
#define TP_CS_1()       GPIO_SetBits(TP_CS_PORT, TP_CS_PIN)
#define TP_CLK_0()      GPIO_ResetBits(TP_CLK_PORT, TP_CLK_PIN)
#define TP_CLK_1()      GPIO_SetBits(TP_CLK_PORT, TP_CLK_PIN)
#define TP_DIN_0()      GPIO_ResetBits(TP_DIN_PORT, TP_DIN_PIN)
#define TP_DIN_1()      GPIO_SetBits(TP_DIN_PORT, TP_DIN_PIN)
#define TP_DOUT_READ()  GPIO_ReadInputDataBit(TP_DOUT_PORT, TP_DOUT_PIN)
#define TP_IRQ_READ()   GPIO_ReadInputDataBit(TP_IRQ_PORT, TP_IRQ_PIN)

/* XPT2046 读 X/Y 坐标的命令(12 位精度) */
#define TP_CMD_X        0x94
#define TP_CMD_Y        0xD4

static void TP_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD | RCC_APB2Periph_GPIOE, ENABLE);

    /* CS、CLK、DIN 推挽输出 */
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;

    GPIO_InitStructure.GPIO_Pin = TP_CS_PIN;
    GPIO_Init(TP_CS_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = TP_CLK_PIN | TP_DIN_PIN;
    GPIO_Init(TP_CLK_PORT, &GPIO_InitStructure);

    /* DOUT、PENIRQ 输入上拉 */
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = TP_DOUT_PIN | TP_IRQ_PIN;
    GPIO_Init(TP_DOUT_PORT, &GPIO_InitStructure);

    TP_CS_1();
    TP_CLK_0();
}

/* 模拟 SPI, 模式 0: 上升沿送数/下降沿后读数 */
static uint16_t TP_SPI_Transfer(uint16_t data)
{
    uint16_t i;
    uint16_t value = 0;

    for (i = 0; i < 16; i++) {
        TP_CLK_0();
        if (data & 0x8000) {
            TP_DIN_1();
        } else {
            TP_DIN_0();
        }
        data <<= 1;
        delay_us(2);
        TP_CLK_1();
        delay_us(2);
        if (TP_DOUT_READ()) {
            value |= 1;
        }
    }
    return value;
}

void TP_Init(void)
{
    TP_GPIO_Init();
}

uint8_t TP_PenDown(void)
{
    /* PENIRQ 为低表示有触摸 */
    return (TP_IRQ_READ() == 0) ? 1 : 0;
}

static uint16_t TP_ReadChannel(uint8_t cmd)
{
    uint16_t value;

    TP_CS_0();
    TP_SPI_Transfer((uint16_t)cmd << 8);   /* 前 8 位为命令 */
    value = TP_SPI_Transfer(0x0000);       /* 后 16 位取转换结果 */
    TP_CS_1();

    return (uint16_t)(value >> 4);         /* 取高 12 位 */
}

uint16_t TP_ReadX(void)
{
    return TP_ReadChannel(TP_CMD_X);
}

uint16_t TP_ReadY(void)
{
    return TP_ReadChannel(TP_CMD_Y);
}
