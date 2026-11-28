//rtc.h

#include"types.h"

//Function declarations for RTC initialization and time operations
void RTC_Init(void);                         //Initialize RTC

void GetRTCTimeInfo(s32 *,s32 *,s32 *);     //Read hour, minute and second

void DisplayRTCTime(u32,u32,u32);           //Display time on LCD

//Function declarations for RTC date operations
void GetRTCDateInfo(s32 *,s32 *,s32 *);     //Read date, month and year

void DisplayRTCDate(u32,u32,u32);           //Display date on LCD

//Function declarations for setting RTC time and date
void SetRTCTimeInfo(u32,u32,u32);           //Set hour, minute and second

void SetRTCDateInfo(u32,u32,u32);           //Set date, month and year

//Function declarations for day-of-week operations
void GetRTCDay(s32 *);                      //Read day of the week

void DisplayRTCDay(u32);                    //Display weekday on LCD

void SetRTCDay(u32);                        //Set day of the week
