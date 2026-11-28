#include <lpc214x.h>
#include "lcd.h"
#include "lcd_defines.h"
#include "rtc_defines.h"
#include "rtc.h"
#include "types.h"

//Select the target microcontroller
#define LPC2129 0
#define LPC2148 1
#define CPU LPC2148

//Lookup table containing the names of the weekdays
char week[][4] = {"SUN","MON","TUE","WED","THU","FRI","SAT"};

//Enumeration for the days of the week
enum days{SUN,MON,TUE,WED,THU,FRI,SAT};

/*---------------------------------------------------
  Function : RTC_Init()

  Purpose  : Initializes the RTC by resetting it,
             configuring the clock source and enabling it.
---------------------------------------------------*/
void RTC_Init(void) 
{
  //Disable and reset the RTC
	CCR = RTC_RESET;

	#if (CPU == LPC2129)
  //Configure prescaler integer and fractional values
	PREINT = PREINT_VAL;
	PREFRAC = PREFRAC_VAL;

  //Enable the RTC
	CCR = RTC_ENABLE; 

	#elif (CPU == LPC2148)

  //Enable the RTC using the external clock source
	CCR = RTC_ENABLE | RTC_CLKSRC; 

	#endif
}

/*---------------------------------------------------
  Function : GetRTCTimeInfo()

  Purpose  : Reads the current hour, minute and second
             values from the RTC.
---------------------------------------------------*/
void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second)
{
	//Read RTC time values and store them through pointers
	*hour = HOUR;
	*minute = MIN;
	*second = SEC;
}

/*---------------------------------------------------
  Function : DisplayRTCTime()

  Purpose  : Displays the RTC time in HH:MM:SS format
             on the first line of the LCD.
---------------------------------------------------*/
void DisplayRTCTime(u32 hour, u32 minute, u32 second)
{
		//Move cursor to the beginning of the first LCD line
		CmdLCD(GOTO_LINE1_POS0);

		//Display hour in two-digit format
		CharLCD((hour/10)+48);
		CharLCD((hour%10)+48);

		//Display separator
		CharLCD(':');

		//Display minute in two-digit format
		CharLCD((minute/10)+0x30);
		CharLCD((minute%10)+0x30);

		//Display separator
		CharLCD(':');

		//Display second in two-digit format
		CharLCD((second/10)+'0');
		CharLCD((second%10)+'0');
}

/*---------------------------------------------------
  Function : GetRTCDateInfo()

  Purpose  : Reads the current date, month and year
             values from the RTC.
---------------------------------------------------*/
void GetRTCDateInfo(s32 *date, s32 *month, s32 *year)
{
	//Read RTC date values and store them through pointers
	*date = DOM;
	*month = MONTH;
	*year = YEAR;
}

/*---------------------------------------------------
  Function : DisplayRTCDate()

  Purpose  : Displays the RTC date in DD/MM/YYYY format
             on the second line of the LCD.
---------------------------------------------------*/
void DisplayRTCDate(u32 date, u32 month, u32 year)
{
	//Move cursor to the beginning of the second LCD line
	CmdLCD(GOTO_LINE2_POS0);

	//Display date in two-digit format
	CharLCD((date/10)+48);
	CharLCD((date%10)+48);

	//Display separator
	CharLCD('/');

	//Display month in two-digit format
	CharLCD((month/10)+0x30);
	CharLCD((month%10)+0x30);

	//Display separator
	CharLCD('/');

	//Display year
	U32LCD(year);	
}

/*---------------------------------------------------
  Function : SetRTCTimeInfo()

  Purpose  : Sets the hour, minute and second values
             in the RTC registers.
---------------------------------------------------*/
void SetRTCTimeInfo(u32 hour, u32 minute, u32 second)
{
	//Update RTC time registers
	HOUR = hour;
	MIN = minute;
	SEC = second;
}

/*---------------------------------------------------
  Function : SetRTCDateInfo()

  Purpose  : Sets the date, month and year values
             in the RTC registers.
---------------------------------------------------*/
void SetRTCDateInfo(u32 date, u32 month, u32 year)
{
	//Update RTC date registers
	DOM = date;
	MONTH = month;
	YEAR = year;
}

/*---------------------------------------------------
  Function : GetRTCDay()

  Purpose  : Reads the current day of the week from the RTC.
---------------------------------------------------*/
void GetRTCDay(s32 *day)
{
	//Read day-of-week value and store it through the pointer
	*day = DOW; 
}

/*---------------------------------------------------
  Function : DisplayRTCDay()

  Purpose  : Displays the weekday name on the first LCD line.
---------------------------------------------------*/
void DisplayRTCDay(u32 day)
{
	//Move cursor to the weekday display position
	CmdLCD(GOTO_LINE1_POS0+11);

	//Display weekday using the lookup table
	StrLCD(week[day]);  
}

/*---------------------------------------------------
  Function : SetRTCDay()

  Purpose  : Sets the day of the week in the RTC register.
---------------------------------------------------*/
void SetRTCDay(u32 day)
{
	//Update RTC day-of-week register
	DOW = day;
}
