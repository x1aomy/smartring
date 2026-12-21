#ifndef __CLOCK_H
#define __CLOCK_H

#include "stm32f10x.h"

typedef struct {
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
} DateTime;

/* 上电后以编译时的日期/时间作为初始时间, 之后自动走时 */
void Clock_Init(void);
void Clock_Set(uint16_t year, uint8_t month, uint8_t day,
               uint8_t hour, uint8_t minute, uint8_t second);
void Clock_Get(DateTime *dt);

#endif
