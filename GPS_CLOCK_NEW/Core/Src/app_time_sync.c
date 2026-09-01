/*
 * app_time_sync.c
 *
 *  Created on: Jun 8, 2026
 *      Author: AE Telelink
 */


#include "app_time_sync.h"
#include "gps_parser.h"
#include "usart.h"
#include "rtc.h"
#include <string.h>
#include <stdio.h>

static char gpsRxBuffer[128];
//static uint8_t lastMinute = 255;
static uint8_t lastSecond = 255;
static uint8_t rtcSynced = 0;
uint8_t endCmd[3] = {0xFF,0xFF,0xFF};

void send_FF()
{

	HAL_UART_Transmit(&huart2,endCmd,3,100);

}

void APP_TimeSync_Task(void)
{
    GPS_Time_t time;
    char txBuffer[50];
    char txBuffer_rtc[50];

    UART1_GetLine(gpsRxBuffer,sizeof(gpsRxBuffer));

    if(strncmp(gpsRxBuffer,"$GNRMC",6) == 0)
    {
        GPS_ParseRMC(gpsRxBuffer);

        time = GPS_GetTimeIST();

        if(time.valid)
        {
        	/****************************************
        	             * GPS -> RTC Synchronization
        	             ****************************************/
        	if(rtcSynced == 0)
        	{
        	    RTC_Time_t rtc;

        	    rtc.hour   = time.hour;
        	    rtc.minute = time.minute;
        	    rtc.second = time.second;

        	    rtc.day    = time.day;
        	    rtc.month  = time.month;
        	    rtc.year   = time.year;

        	    RTC_SetTime(&rtc);


        	    rtcSynced = 1;

        	   // UART2_Print("RTC synced from GPS\r\n");
        	}

        	 RTC_Time_t time_r;
        	 RTC_GetTime(&time_r);
        	        	    sprintf(txBuffer_rtc,
        	        	                   		 "rtc_time=\"%02d:%02d:%02d\"",
        	        	                           time_r.hour,
        	        	                           time_r.minute,
        	        	                           time_r.second);

        	        	                   UART2_Print(txBuffer_rtc);



        	        	            /****************************************
        	                        * Print GPS Time Every Second
        	                        ****************************************/


        	if(time.second != lastSecond) //if(time.minute != lastMinute)// prints time evy second changes
            {
        		lastSecond = time.second;

                sprintf(txBuffer,
                		 "t0.txt=\"%02d:%02d:%02d\"",
                        time.hour,
                        time.minute,
                        time.second);

                UART2_Print(txBuffer);
                send_FF();


            }
        }
    }
}
