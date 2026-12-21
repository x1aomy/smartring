#ifndef __LCD_H
#define __LCD_H

#include "stm32f10x.h"

#define LCD_W 320
#define LCD_H 240

#define WHITE   0xFFFF
#define BLACK   0x0000
#define BLUE    0x001F
#define RED     0xF800
#define GREEN   0x07E0
#define CYAN    0x07FF
#define YELLOW  0xFFE0
#define GRAY    0x8410
#define LIGHTBLUE 0x5D7D
#define NAVY    0x0010
#define ORANGE  0xFC40
#define RGB565(r, g, b)  (((uint16_t)(r) & 0x1F) << 11 | ((uint16_t)(g) & 0x3F) << 5 | ((uint16_t)(b) & 0x1F))

void LCD_Init(void);
void LCD_DisplayOn(void);
void LCD_Clear(uint16_t color);
void LCD_FillRect(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color);
void LCD_DrawRect(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color);
void LCD_ShowChar(uint16_t x, uint16_t y, char ch, uint16_t fc, uint16_t bc);
void LCD_ShowString(uint16_t x, uint16_t y, const char *str, uint16_t fc, uint16_t bc);
void LCD_ShowStringScale(uint16_t x, uint16_t y, const char *str, uint8_t scale,
                         uint16_t fc, uint16_t bc);
void LCD_ShowNum(uint16_t x, uint16_t y, uint32_t num, uint8_t len,
                 uint16_t fc, uint16_t bc);

/* 16x16 汉字; 文本串中 0x80|序号 表示一个汉字, 其余字节为 ASCII */
void LCD_ShowCN(uint16_t x, uint16_t y, uint8_t index, uint16_t fc, uint16_t bc);
void LCD_ShowText(uint16_t x, uint16_t y, const uint8_t *text, uint16_t fc, uint16_t bc);

/* 扩展汉字字库(font_ext): 步/数/加/速/三/轴/晃/动/计 */
void LCD_ShowExtCN(uint16_t x, uint16_t y, uint8_t index, uint16_t fc, uint16_t bc);
void LCD_ShowExtText(uint16_t x, uint16_t y, const uint8_t *text, uint16_t fc, uint16_t bc);

#endif
