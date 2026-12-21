#include "clock.h"
#include "systick.h"
#include <string.h>

static DateTime g_base;
static uint32_t g_base_ms;

static const uint8_t g_days_in_month[12] = {
    31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
};

static uint8_t Clock_IsLeap(uint16_t year)
{
    return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) ? 1 : 0;
}

static uint8_t Clock_DaysOfMonth(uint16_t year, uint8_t month)
{
    if (month < 1 || month > 12) {
        return 30;
    }
    if (month == 2 && Clock_IsLeap(year)) {
        return 29;
    }
    return g_days_in_month[month - 1];
}

static uint8_t Clock_MonthFromName(const char *name)
{
    static const char *months[12] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    uint8_t i;

    for (i = 0; i < 12; i++) {
        if (strncmp(name, months[i], 3) == 0) {
            return (uint8_t)(i + 1);
        }
    }
    return 1;
}

void Clock_Set(uint16_t year, uint8_t month, uint8_t day,
               uint8_t hour, uint8_t minute, uint8_t second)
{
    g_base.year = year;
    g_base.month = month;
    g_base.day = day;
    g_base.hour = hour;
    g_base.minute = minute;
    g_base.second = second;
    g_base_ms = Systick_GetMs();
}

static int Clock_Atoi(const char *s, int len)
{
    int value = 0;
    int i;

    for (i = 0; i < len; i++) {
        if (*s >= '0' && *s <= '9') {
            value = value * 10 + (*s - '0');
        }
        s++;
    }
    return value;
}

void Clock_Init(void)
{
    const char *date = __DATE__;
    const char *time = __TIME__;
    char mon[4];
    int day;
    int year;
    int hour;
    int minute;
    int second;

    /* __DATE__ 形如 "Dec 21 2026", __TIME__ 形如 "15:50:45" */
    mon[0] = date[0];
    mon[1] = date[1];
    mon[2] = date[2];
    mon[3] = '\0';
    day = Clock_Atoi(date + 4, 2);
    year = Clock_Atoi(date + 7, 4);
    hour = Clock_Atoi(time, 2);
    minute = Clock_Atoi(time + 3, 2);
    second = Clock_Atoi(time + 6, 2);

    Clock_Set((uint16_t)year, Clock_MonthFromName(mon), (uint8_t)day,
              (uint8_t)hour, (uint8_t)minute, (uint8_t)second);
}

void Clock_Get(DateTime *dt)
{
    uint32_t elapsed;
    uint32_t days;
    uint32_t sec_of_day;
    uint16_t year;
    uint8_t month;

    elapsed = (Systick_GetMs() - g_base_ms) / 1000UL;

    /* 先把基准时间折算成当天的秒数 */
    sec_of_day = (uint32_t)g_base.hour * 3600UL +
                 (uint32_t)g_base.minute * 60UL + g_base.second + elapsed;
    days = sec_of_day / 86400UL;
    sec_of_day %= 86400UL;

    dt->hour = (uint8_t)(sec_of_day / 3600UL);
    dt->minute = (uint8_t)((sec_of_day % 3600UL) / 60UL);
    dt->second = (uint8_t)(sec_of_day % 60UL);

    year = g_base.year;
    month = g_base.month;
    dt->day = g_base.day;

    while (days > 0) {
        uint8_t dim = Clock_DaysOfMonth(year, month);
        if (days > (uint32_t)(dim - dt->day)) {
            days -= (uint32_t)(dim - dt->day + 1);
            dt->day = 1;
            month++;
            if (month > 12) {
                month = 1;
                year++;
            }
        } else {
            dt->day = (uint8_t)(dt->day + days);
            days = 0;
        }
    }

    dt->year = year;
    dt->month = month;
}
