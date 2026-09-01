#include "gps_parser.h"
#include <string.h>
#include <stdint.h>
static GPS_Time_t gpsTime;

void GPS_ParseRMC(char *sentence)
{
    char *token;
    uint8_t field = 0;

    token = strtok(sentence, ",");

    while(token != NULL)
    {
        if(field == 1)
        {
            if(strlen(token) >= 6)
            {
                gpsTime.hour =
                    ((token[0]-'0')*10) + (token[1]-'0');

                gpsTime.minute =
                    ((token[2]-'0')*10) + (token[3]-'0');

                gpsTime.second =
                    ((token[4]-'0')*10) + (token[5]-'0');

                /* UTC -> IST */

                gpsTime.minute += 30;

                if(gpsTime.minute >= 60)
                {
                    gpsTime.minute -= 60;
                    gpsTime.hour++;
                }

                gpsTime.hour += 5;

                if(gpsTime.hour >= 24)
                {
                    gpsTime.hour -= 24;
                }

                gpsTime.valid = 1;
            }
            break;
        }

        token = strtok(NULL,",");
        field++;
    }
}

GPS_Time_t GPS_GetTimeIST(void)
{
    return gpsTime;
}
