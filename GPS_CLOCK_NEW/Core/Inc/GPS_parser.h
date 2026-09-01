/*
 * GPS_parser.h
 *
 *  Created on: Jun 8, 2026
 *      Author: AE Telelink
 */

#ifndef INC_GPS_PARSER_H_
#define INC_GPS_PARSER_H_
#include<stdint.h>
typedef struct
{
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint8_t day;
    uint8_t month;
    uint16_t year;

    uint8_t valid;
}GPS_Time_t;

void GPS_ParseRMC(char *sentence);
GPS_Time_t GPS_GetTimeIST(void);
#endif /* INC_GPS_PARSER_H_ */
