#ifndef __FONT_EXT_H
#define __FONT_EXT_H

#include "stm32f10x.h"

/* 扩展汉字字库 (步/数/加/速/三/轴/晃/动/计)
 * 文本串中用 0x80|序号 表示一个扩展汉字, 与 font_cn 的用法一致,
 * 通过 LCD_ShowExtText 显示。 */
#define EXT(cn)            ((uint8_t)(0x80 | (cn)))

#define EXT_BU             0   /* 步 */
#define EXT_SHU            1   /* 数 */
#define EXT_JIA            2   /* 加 */
#define EXT_SU             3   /* 速 */
#define EXT_SAN            4   /* 三 */
#define EXT_ZHOU           5   /* 轴 */
#define EXT_HUANG          6   /* 晃 */
#define EXT_DONG           7   /* 动 */
#define EXT_JI             8   /* 计 */

#define EXT_COUNT          9

extern const uint8_t g_font_ext[EXT_COUNT][32];

#endif
