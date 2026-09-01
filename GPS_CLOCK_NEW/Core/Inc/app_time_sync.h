/*
 * app_time_sync.h
 *
 *  Created on: Jun 8, 2026
 *      Author: AE Telelink
 */

#ifndef INC_APP_TIME_SYNC_H_
#define INC_APP_TIME_SYNC_H_

void APP_TimeSync_Task(void);
void send_FF();
typedef union
{
	unsigned long long time;
	struct
	{
		unsigned long seconds: 	6; //0-63, 0-59
		unsigned long mins: 	6; //0-63. 0-59
		unsigned long hour: 	5; //0-31, 0-23 //24 hour format
		unsigned long date: 	5; //0-31, 1-31
		unsigned long month: 	4; //0-11, 1 - 12
		unsigned long year: 	7; //0-63, 2000 - 2063
		unsigned long milliseconds:	10;
	}bit;

}rtc_time_t;

#endif /* INC_APP_TIME_SYNC_H_ */
