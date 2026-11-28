#include <LPC21xx.h>
#include "types.h"
#include "defines.h"
#include "kpm_defines.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "delay.h"
#include "rtc.h"
#include "kpm.h"
#include "time_edit.h"
extern s32 hour,min,sec,date,month,year,day;
u32 st_hour=9,st_min=0,en_hour=18,en_min=0;

/*---------------------------------------------------
  Function : RTC_edit()

  Purpose  : Allows the user to modify RTC hour,
             minute and second through the keypad.
---------------------------------------------------*/
void RTC_edit(void)
{
  u32 user_hour=0,user_min=0,user_sec=0;
    u32 op=0;
    u8 lastKey;

    // Read existing RTC time
    GetRTCTimeInfo(&user_hour,&user_min,&user_sec);

    while(1)
    {
			// Display the RTC time editing menu.
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("1.HH 2.MM");

        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("3.SS 4.EXIT");
      // Read the selected menu option.
		    op=KeyScan();
        op=op-48;
      // Perform the operation based on user selection.
        switch(op)
        {
            case 1:
							  // Accept and validate the new hour.
                user_hour=0;

                CmdLCD(CLEAR_LCD);
                CmdLCD(GOTO_LINE1_POS0);
                StrLCD("Enter hour:");

                CmdLCD(GOTO_LINE2_POS0);
                ReadNum2(&user_hour,&lastKey);

                if(user_hour<=23)
                    SetRTCTimeInfo(user_hour,user_min,user_sec);
                else
                {
									 // Display an error for invalid hour.
                    CmdLCD(CLEAR_LCD);
                    StrLCD("Invalid hour");
                    delay_ms(1000);
                }
                break;

            case 2:
							   // Accept and validate the new minute.
                user_min=0;

                CmdLCD(CLEAR_LCD);
                CmdLCD(GOTO_LINE1_POS0);
                StrLCD("Enter minute:");

                CmdLCD(GOTO_LINE2_POS0);
                ReadNum2(&user_min,&lastKey);

                if(user_min<=59)
                    SetRTCTimeInfo(user_hour,user_min,user_sec);
                else
                {
									// Display an error for invalid minute.
                    CmdLCD(CLEAR_LCD);
                    StrLCD("Invalid minute");
                    delay_ms(1000);
                }
                break;

            case 3:
							   // Accept and validate the new second.
                user_sec=0;

                CmdLCD(CLEAR_LCD);
                CmdLCD(GOTO_LINE1_POS0);
                StrLCD("Enter second:");

                CmdLCD(GOTO_LINE2_POS0);
                ReadNum2(&user_sec,&lastKey);

                if(user_sec<=59)
                    SetRTCTimeInfo(user_hour,user_min,user_sec);
                else
                {
									 // Display an error for invalid second.
                    CmdLCD(CLEAR_LCD);
                    StrLCD("Invalid second");
                    delay_ms(1000);
                }
                break;

            case 4:
							// Exit the RTC editing menu.
                return;

            default:
							// Handle invalid menu selection.
                CmdLCD(CLEAR_LCD);
                StrLCD("Invalid option");
                delay_ms(1000);
                break;
        }
    }
}
  
/*---------------------------------------------------
  Function : Lab_time_edit()

  Purpose  : Allows the user to configure laboratory
             start time and end time through the keypad.
---------------------------------------------------*/																						 
void Lab_time_edit(u32 *st_hour,u32 *st_min,u32 *en_hour,u32 *en_min)
{
    u32 op=0;

    // Display the laboratory time configuration menu.
LT:  CmdLCD(CLEAR_LCD);
    CmdLCD(GOTO_LINE1_POS0);
    StrLCD("1.StartTime");
    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("2.EndTime");
    CmdLCD(GOTO_LINE1_POS0+11);
    StrLCD("3.Exit");

    // Read the selected menu option.
    op=KeyScan();
    op=op-48;

    // Configure the laboratory start time.
    if(op==1)
    {
        starttime_edit(st_hour,st_min);
        goto LT;
    }

    // Configure the laboratory end time.
    if(op==2)
    {
        endtime_edit(en_hour,en_min);
    }

    // Exit the laboratory time configuration menu.
    if(op==3)
        return;
}

/*---------------------------------------------------
  Function : starttime_edit()

  Purpose  : Reads and updates the laboratory start
             hour and minute with input validation.
---------------------------------------------------*/
void starttime_edit(u32 *st_hour,u32 *st_min)
{
    u8 lastKey;

    // Display the start hour entry prompt.
sHOUR:  CmdLCD(CLEAR_LCD);
    CmdLCD(GOTO_LINE1_POS0);
    StrLCD("Edit ST Hour:");
    CmdLCD(GOTO_LINE2_POS0);

    // Read and validate the start hour.
    ReadNum2(st_hour,&lastKey);
    if(*st_hour>23)
    {
        // Display an error and request the hour again.
        CmdLCD(CLEAR_LCD);
        StrLCD("INVALID HOUR");
        delay_ms(1000);
        goto sHOUR;
    }

    // Display the start minute entry prompt.
sMIN:
    CmdLCD(CLEAR_LCD);
    CmdLCD(GOTO_LINE1_POS0);
    StrLCD("Edit ST Min:");
    CmdLCD(GOTO_LINE2_POS0);

    // Read and validate the start minute.
    ReadNum2(st_min,&lastKey);
    if(*st_min>59)
    {
        // Display an error and request the minute again.
        CmdLCD(CLEAR_LCD);
        StrLCD("INVALID MIN");
        delay_ms(1000);
        goto sMIN;
    }

    // Display the updated laboratory start time.
    delay_s(1);
    display_starttime();
    delay_s(2);
}
/*---------------------------------------------------
  Function : endtime_edit()

  Purpose  : Reads and updates the laboratory end
             hour and minute with input validation.
---------------------------------------------------*/
void endtime_edit(u32 *en_hour,u32 *en_min)
{
    u8 lastKey;

    // Display the end hour entry prompt.
eHOUR:
    CmdLCD(CLEAR_LCD);
    CmdLCD(GOTO_LINE1_POS0);
    StrLCD("Edit EN Hour:");
    CmdLCD(GOTO_LINE2_POS0);

    // Read and validate the end hour.
    ReadNum2(en_hour,&lastKey);
    if(*en_hour>23)
    {
        // Display an error and request the hour again.
        CmdLCD(CLEAR_LCD);
        StrLCD("INVALID HOUR");
        delay_ms(1000);
        goto eHOUR;
    }

    // Display the end minute entry prompt.
eMIN:
    CmdLCD(CLEAR_LCD);
    CmdLCD(GOTO_LINE1_POS0);
    StrLCD("Edit EN Min:");
    CmdLCD(GOTO_LINE2_POS0);

    // Read and validate the end minute.
    ReadNum2(en_min,&lastKey);
    if(*en_min>59)
    {
        // Display an error and request the minute again.
        CmdLCD(CLEAR_LCD);
        StrLCD("INVALID MIN");
        delay_ms(1000);
        goto eMIN;
    }

    // Display the updated laboratory end time.
    delay_s(1);
    display_endtime();
    delay_s(2);
}

/*---------------------------------------------------
  Function : display_starttime()

  Purpose  : Displays the updated laboratory start
             time on the LCD.
---------------------------------------------------*/
void display_starttime(void)
{
 // Display the updated start time heading.
 CmdLCD(CLEAR_LCD);
 CmdLCD(GOTO_LINE1_POS0);
 StrLCD("Updated st time:");
 // Display the start hour and minute in HH:MM format.
 CmdLCD(GOTO_LINE2_POS0);
 U32LCD(st_hour);
 CmdLCD(GOTO_LINE2_POS0+2);
 CharLCD(':');
  CmdLCD(GOTO_LINE2_POS0+3);
 U32LCD(st_min);
 }

/*---------------------------------------------------
  Function : display_endtime()

  Purpose  : Displays the updated laboratory end
             time on the LCD.
---------------------------------------------------*/
void display_endtime(void)
{
// Display the updated end time heading.
 CmdLCD(CLEAR_LCD);
 CmdLCD(GOTO_LINE1_POS0);
 StrLCD("Updated en time:");
 // Display the end hour and minute in HH:MM format.
  CmdLCD(GOTO_LINE2_POS0);
 U32LCD(en_hour);
  CmdLCD(GOTO_LINE2_POS0+2);
 CharLCD(':');
  CmdLCD(GOTO_LINE2_POS0+3);
 U32LCD(en_min);
 }

 /*---------------------------------------------------
  Function : time_boundary_check()

  Purpose  : Checks whether the current RTC hour is
             within the configured laboratory time.
---------------------------------------------------*/
int time_boundary_check(void)
{
	/* Check whether the current RTC hour is within the
   configured laboratory start and end hours.*/
  if(((HOUR>=st_hour) && (HOUR<en_hour)) )
  {
    return 1;
	}
  else
    return 0;
}



	       
