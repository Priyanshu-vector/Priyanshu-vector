#include"gps.h"



GPS_TimeDate_t gps_data;


void Parse_GPRMC(char *gps_sentence)
{
    char *token;
    uint8_t token_num = 0;

    token = strtok(gps_sentence, ","); //

    while(token != NULL)
    {
        switch(token_num)
        {
            case 1:     // UTC Time
            {
                gps_data.hour =
                    (token[0]-'0')*10 +
                    (token[1]-'0');

                gps_data.minute =
                    (token[2]-'0')*10 +
                    (token[3]-'0');

                gps_data.second =
                    (token[4]-'0')*10 +
                    (token[5]-'0');

                break;
            }

            case 2:     // Status
            {
                if(token[0] == 'A')
                    gps_data.valid = 1;
                else
                    gps_data.valid = 0;

                break;
            }

            case 9:     // Date
            {
                gps_data.day =
                    (token[0]-'0')*10 +
                    (token[1]-'0');

                gps_data.month =
                    (token[2]-'0')*10 +
                    (token[3]-'0');

                gps_data.year =
                    (token[4]-'0')*10 +
                    (token[5]-'0');

                break;
            }
        }

        token = strtok(NULL, ",");
        token_num++;
    }
}
