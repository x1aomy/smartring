#include "lcd.h"
#include "font.h"
#include "font_cn.h"
#include "font_ext.h"
#include "systick.h"

#define LCD_CMD     (*(volatile uint16_t *)0x60000000)
#define LCD_DATA    (*(volatile uint16_t *)0x60020000)

static void LCD_WriteReg(uint8_t reg)
{
    LCD_CMD = reg;
}

static void LCD_WriteData(uint16_t data)
{
    LCD_DATA = data;
}

static void LCD_WriteRegData(uint8_t reg, uint8_t data)
{
    LCD_WriteReg(reg);
    LCD_WriteData(data);
}

static void LCD_FSMC_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    FSMC_NORSRAMInitTypeDef FSMC_NORSRAMInitStructure;
    FSMC_NORSRAMTimingInitTypeDef Timing;

    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_FSMC, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD | RCC_APB2Periph_GPIOE | RCC_APB2Periph_AFIO, ENABLE);

    /* 复位脚 PE1, 背光脚 PD12 (原理图第 5 页) */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOE, &GPIO_InitStructure);
    GPIO_SetBits(GPIOE, GPIO_Pin_1);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    GPIO_ResetBits(GPIOD, GPIO_Pin_12);       /* 先关背光, 初始化完成后再开 */

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_4 | GPIO_Pin_5 |
                                  GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 |
                                  GPIO_Pin_11 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 |
                                  GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOE, &GPIO_InitStructure);

    Timing.FSMC_AddressSetupTime = 0x0F;
    Timing.FSMC_AddressHoldTime = 0x00;
    Timing.FSMC_DataSetupTime = 0x14;
    Timing.FSMC_BusTurnAroundDuration = 0x00;
    Timing.FSMC_CLKDivision = 0x00;
    Timing.FSMC_DataLatency = 0x00;
    Timing.FSMC_AccessMode = FSMC_AccessMode_A;

    FSMC_NORSRAMInitStructure.FSMC_Bank = FSMC_Bank1_NORSRAM1;
    FSMC_NORSRAMInitStructure.FSMC_DataAddressMux = FSMC_DataAddressMux_Disable;
    FSMC_NORSRAMInitStructure.FSMC_MemoryType = FSMC_MemoryType_SRAM;
    FSMC_NORSRAMInitStructure.FSMC_MemoryDataWidth = FSMC_MemoryDataWidth_16b;
    FSMC_NORSRAMInitStructure.FSMC_BurstAccessMode = FSMC_BurstAccessMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignalPolarity = FSMC_WaitSignalPolarity_Low;
    FSMC_NORSRAMInitStructure.FSMC_WrapMode = FSMC_WrapMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignalActive = FSMC_WaitSignalActive_BeforeWaitState;
    FSMC_NORSRAMInitStructure.FSMC_WriteOperation = FSMC_WriteOperation_Enable;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignal = FSMC_WaitSignal_Disable;
    FSMC_NORSRAMInitStructure.FSMC_ExtendedMode = FSMC_ExtendedMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WriteBurst = FSMC_WriteBurst_Disable;
    FSMC_NORSRAMInitStructure.FSMC_ReadWriteTimingStruct = &Timing;
    FSMC_NORSRAMInitStructure.FSMC_WriteTimingStruct = &Timing;
    FSMC_NORSRAMInit(&FSMC_NORSRAMInitStructure);
    FSMC_NORSRAMCmd(FSMC_Bank1_NORSRAM1, ENABLE);
}

static void LCD_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    LCD_WriteReg(0x2A);
    LCD_WriteData(x0 >> 8);
    LCD_WriteData(x0 & 0xFF);
    LCD_WriteData(x1 >> 8);
    LCD_WriteData(x1 & 0xFF);
    LCD_WriteReg(0x2B);
    LCD_WriteData(y0 >> 8);
    LCD_WriteData(y0 & 0xFF);
    LCD_WriteData(y1 >> 8);
    LCD_WriteData(y1 & 0xFF);
    LCD_WriteReg(0x2C);
}

void LCD_Init(void)
{
    LCD_FSMC_Init();

    /* 硬复位 ILI9341 */
    GPIO_ResetBits(GPIOE, GPIO_Pin_1);
    delay_ms(50);
    GPIO_SetBits(GPIOE, GPIO_Pin_1);
    delay_ms(50);

    LCD_WriteReg(0xCA);
    LCD_WriteData(0xC3);
    LCD_WriteData(0x08);
    LCD_WriteData(0x50);
    LCD_WriteReg(0xC9);
    LCD_WriteData(0xC3);
    LCD_WriteData(0x08);
    LCD_WriteData(0x50);
    LCD_WriteRegData(0xCF, 0x00); LCD_WriteData(0xC1); LCD_WriteData(0x30);
    LCD_WriteRegData(0xED, 0x64); LCD_WriteData(0x03); LCD_WriteData(0x12); LCD_WriteData(0x81);
    LCD_WriteRegData(0xE8, 0x85); LCD_WriteData(0x00); LCD_WriteData(0x78);
    LCD_WriteRegData(0xCB, 0x39); LCD_WriteData(0x2C); LCD_WriteData(0x00); LCD_WriteData(0x34); LCD_WriteData(0x02);
    LCD_WriteRegData(0xF7, 0x20);
    LCD_WriteRegData(0xEA, 0x00); LCD_WriteData(0x00);
    LCD_WriteRegData(0xC0, 0x23);
    LCD_WriteRegData(0xC1, 0x10);
    LCD_WriteRegData(0xC5, 0x3D); LCD_WriteData(0x28);
    LCD_WriteRegData(0xC7, 0x86);
    LCD_WriteRegData(0x36, 0x28);
    LCD_WriteRegData(0x3A, 0x55);
    LCD_WriteRegData(0xB1, 0x00); LCD_WriteData(0x18);
    LCD_WriteRegData(0xF2, 0x00);
    LCD_WriteRegData(0x26, 0x01);
    LCD_WriteReg(0xE0);
    LCD_WriteData(0x0F); LCD_WriteData(0x2A); LCD_WriteData(0x28); LCD_WriteData(0x0B);
    LCD_WriteData(0x0F); LCD_WriteData(0x06); LCD_WriteData(0x24); LCD_WriteData(0xA5);
    LCD_WriteData(0x3B); LCD_WriteData(0x08); LCD_WriteData(0x4D); LCD_WriteData(0x0B);
    LCD_WriteData(0x15); LCD_WriteData(0xBA); LCD_WriteData(0x3F);
    LCD_WriteReg(0xE1);
    LCD_WriteData(0x0F); LCD_WriteData(0x3A); LCD_WriteData(0x38); LCD_WriteData(0x0B);
    LCD_WriteData(0x0D); LCD_WriteData(0x07); LCD_WriteData(0x25); LCD_WriteData(0xA5);
    LCD_WriteData(0x36); LCD_WriteData(0x0A); LCD_WriteData(0x4E); LCD_WriteData(0x0A);
    LCD_WriteData(0x14); LCD_WriteData(0xB4); LCD_WriteData(0x3F);

    LCD_WriteReg(0x11);
    delay_ms(120);
    LCD_WriteReg(0x29);
    delay_ms(20);

    LCD_Clear(BLACK);
    GPIO_SetBits(GPIOD, GPIO_Pin_12);          /* 打开背光 */
}

/* 每次主循环调用: 强制退出睡眠/开启显示, 保证屏幕常亮。
   即使 ISP 跳转后 ILI9341 处于异常状态, 也能被重新唤醒。 */
void LCD_DisplayOn(void)
{
    LCD_WriteReg(0x11);   /* Sleep Out */
    LCD_WriteReg(0x29);   /* Display On */
}

void LCD_Clear(uint16_t color)
{
    uint32_t i;
    LCD_SetWindow(0, 0, LCD_W - 1, LCD_H - 1);
    for (i = 0; i < (uint32_t)LCD_W * LCD_H; i++) {
        LCD_WriteData(color);
    }
}

void LCD_ShowChar(uint16_t x, uint16_t y, char ch, uint16_t fc, uint16_t bc)
{
    uint8_t i, j;
    uint8_t index = (uint8_t)ch - 0x20;

    if (index > 94) index = 0;

    LCD_SetWindow(x, y, x + 7, y + 15);
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 8; j++) {
            LCD_WriteData((g_font_8x16[index][i] & (1 << (7 - j))) ? fc : bc);
        }
    }
}

void LCD_ShowString(uint16_t x, uint16_t y, const char *str, uint16_t fc, uint16_t bc)
{
    while (*str) {
        if (x + 8 > LCD_W) break;
        LCD_ShowChar(x, y, *str++, fc, bc);
        x += 8;
    }
}

void LCD_FillRect(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color)
{
    uint32_t i;
    uint32_t total;

    if (x0 > x1 || y0 > y1) return;
    if (x1 >= LCD_W) x1 = LCD_W - 1;
    if (y1 >= LCD_H) y1 = LCD_H - 1;

    LCD_SetWindow(x0, y0, x1, y1);
    total = (uint32_t)(x1 - x0 + 1) * (uint32_t)(y1 - y0 + 1);
    for (i = 0; i < total; i++) {
        LCD_WriteData(color);
    }
}

void LCD_DrawRect(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color)
{
    LCD_FillRect(x0, y0, x1, y0, color);
    LCD_FillRect(x0, y1, x1, y1, color);
    LCD_FillRect(x0, y0, x0, y1, color);
    LCD_FillRect(x1, y0, x1, y1, color);
}

void LCD_ShowStringScale(uint16_t x, uint16_t y, const char *str, uint8_t scale,
                         uint16_t fc, uint16_t bc)
{
    uint8_t i, j, k, m;
    uint8_t index;

    if (scale == 0) scale = 1;
    while (*str && x + 8 * scale <= LCD_W) {
        index = (uint8_t)*str++ - 0x20;
        if (index > 94) index = 0;
        LCD_SetWindow(x, y, x + 8 * scale - 1, y + 16 * scale - 1);
        for (i = 0; i < 16; i++) {
            for (k = 0; k < scale; k++) {
                for (j = 0; j < 8; j++) {
                    for (m = 0; m < scale; m++) {
                        LCD_WriteData((g_font_8x16[index][i] & (1 << (7 - j))) ? fc : bc);
                    }
                }
            }
        }
        x += 8 * scale;
    }
}

void LCD_ShowNum(uint16_t x, uint16_t y, uint32_t num, uint8_t len,
                 uint16_t fc, uint16_t bc)
{
    char buf[12];
    uint8_t i;

    if (len == 0 || len > 10) len = 10;
    buf[len] = '\0';
    for (i = 0; i < len; i++) {
        buf[len - 1 - i] = (char)('0' + (num % 10));
        num /= 10;
    }
    LCD_ShowString(x, y, buf, fc, bc);
}

void LCD_ShowCN(uint16_t x, uint16_t y, uint8_t index, uint16_t fc, uint16_t bc)
{
    uint8_t i, j;
    uint16_t bits;
    const uint8_t *font;

    if (index >= CN_COUNT) return;
    font = g_font_cn[index];

    LCD_SetWindow(x, y, x + 15, y + 15);
    for (i = 0; i < 16; i++) {
        bits = (uint16_t)(font[2 * i] << 8) | font[2 * i + 1];
        for (j = 0; j < 16; j++) {
            LCD_WriteData((bits & (1 << (15 - j))) ? fc : bc);
        }
    }
}

void LCD_ShowText(uint16_t x, uint16_t y, const uint8_t *text, uint16_t fc, uint16_t bc)
{
    uint8_t ch;

    while (*text) {
        ch = *text++;
        if (ch & 0x80) {
            if (x + 16 > LCD_W) break;
            LCD_ShowCN(x, y, (uint8_t)(ch & 0x7F), fc, bc);
            x += 16;
        } else {
            if (x + 8 > LCD_W) break;
            LCD_ShowChar(x, y, (char)ch, fc, bc);
            x += 8;
        }
    }
}

/* 显示一个扩展汉字(font_ext) */
void LCD_ShowExtCN(uint16_t x, uint16_t y, uint8_t index, uint16_t fc, uint16_t bc)
{
    uint8_t i, j;
    uint16_t bits;
    const uint8_t *font;

    if (index >= EXT_COUNT) return;
    font = g_font_ext[index];

    LCD_SetWindow(x, y, x + 15, y + 15);
    for (i = 0; i < 16; i++) {
        bits = (uint16_t)(font[2 * i] << 8) | font[2 * i + 1];
        for (j = 0; j < 16; j++) {
            LCD_WriteData((bits & (1 << (15 - j))) ? fc : bc);
        }
    }
}

/* 显示扩展文本串: 0x80|序号 -> 扩展汉字, 其余为 ASCII */
void LCD_ShowExtText(uint16_t x, uint16_t y, const uint8_t *text, uint16_t fc, uint16_t bc)
{
    uint8_t ch;

    while (*text) {
        ch = *text++;
        if (ch & 0x80) {
            if (x + 16 > LCD_W) break;
            LCD_ShowExtCN(x, y, (uint8_t)(ch & 0x7F), fc, bc);
            x += 16;
        } else {
            if (x + 8 > LCD_W) break;
            LCD_ShowChar(x, y, (char)ch, fc, bc);
            x += 8;
        }
    }
}
