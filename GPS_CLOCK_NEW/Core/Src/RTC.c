#include "RTC.h"
#include "i2c.h"

static uint8_t DecToBCD(uint8_t val)
{
    return ((val / 10) << 4) | (val % 10);
}

static uint8_t BCDToDec(uint8_t val)
{
    return ((val >> 4) * 10) + (val & 0x0F);
}

void RTC_Init(void)
{
    /* Nothing required for DS3231 */
}

void RTC_SetTime(RTC_Time_t *time)
{
    uint8_t data[7];

    data[0] = DecToBCD(time->second);
    data[1] = DecToBCD(time->minute);
    data[2] = DecToBCD(time->hour);
    data[3] = 1;    /* Day of week */
    data[4] = DecToBCD(time->day);
    data[5] = DecToBCD(time->month);
    data[6] = DecToBCD(time->year - RTC_CURR_CENTURY);

    HAL_I2C_Mem_Write(&hi2c1,
                      DS3231_ADDR,
                      0x00,
                      I2C_MEMADD_SIZE_8BIT,
                      data,
                      7,
                      100);
}

void RTC_GetTime(RTC_Time_t *time)
{
    uint8_t data[7];

    HAL_I2C_Mem_Read(&hi2c1,
                     DS3231_ADDR,
                     0x00,
                     I2C_MEMADD_SIZE_8BIT,
                     data,
                     7,
                     100);

    time->second = BCDToDec(data[0] & 0x7F);
    time->minute = BCDToDec(data[1] & 0x7F);
    time->hour   = BCDToDec(data[2] & 0x3F);

    time->day    = BCDToDec(data[4] & 0x3F);
    time->month  = BCDToDec(data[5] & 0x1F);
    time->year   = 2000 + BCDToDec(data[6]);
}
