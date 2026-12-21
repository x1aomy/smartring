#ifndef __FONT_CN_H
#define __FONT_CN_H

#include "stm32f10x.h"

/* 文本串中用一个字节表示汉字: 0x80 | 汉字序号; ASCII 字符直接用原字节 */
#define CN(id)          ((uint8_t)(0x80 | (id)))

#define CN_ZHI          0   /* 智 */
#define CN_NENG         1   /* 能 */
#define CN_SHOU         2   /* 手 */
#define CN_HUAN         3   /* 环 */
#define CN_XING         4   /* 姓 */
#define CN_MING         5   /* 名 */
#define CN_MING2        6   /* 明 */
#define CN_YU           7   /* 宇 */
#define CN_XUE          8   /* 学 */
#define CN_HAO          9   /* 号 */
#define CN_SHI          10  /* 时 */
#define CN_JIAN         11  /* 间 */
#define CN_WEN          12  /* 温 */
#define CN_DU           13  /* 度 */
#define CN_SHI2         14  /* 湿 */
#define CN_CHU          15  /* 触 */
#define CN_MO           16  /* 摸 */
#define CN_QIE          17  /* 切 */
#define CN_HUAN2        18  /* 换 */
#define CN_JIE          19  /* 界 */
#define CN_MIAN         20  /* 面 */
#define CN_JIAN2        21  /* 监 */
#define CN_CE           22  /* 测 */
#define CN_RI           23  /* 日 */
#define CN_QI           24  /* 期 */
#define CN_FAN          25  /* 返 */
#define CN_HUI          26  /* 回 */
#define CN_XIN          27  /* 信 */
#define CN_XI           28  /* 息 */

#define CN_COUNT        29

extern const uint8_t g_font_cn[CN_COUNT][32];

#endif
