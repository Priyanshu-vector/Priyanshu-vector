#ifndef RTC_H_
#define RTC_H_

#include "stm32f1xx_hal.h"
#include <stdint.h>

#define DS3231_ADDR    (0x68 << 1)

typedef struct
{
    uint8_t second;
    uint8_t minute;
    uint8_t hour;

    uint8_t day;
    uint8_t month;
    uint16_t year;

}RTC_Time_t;
static uint16_t RTC_CURR_CENTURY= 2000;
void RTC_Init(void);
void RTC_SetTime(RTC_Time_t *time);
void RTC_GetTime(RTC_Time_t *time);

#endif
