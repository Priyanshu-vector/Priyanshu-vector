#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>


typedef struct
{
    uint8_t hour;
    uint8_t minute;
    uint8_t second;

    uint8_t day;
    uint8_t month;
    uint8_t year;

    uint8_t valid;
}GPS_TimeDate_t;

extern GPS_TimeDate_t gps_data;

void Parse_GPRMC(char *gps_sentence);
uint8_t DecToBCD(uint8_t val);
uint8_t BCDToDec(uint8_t val);
