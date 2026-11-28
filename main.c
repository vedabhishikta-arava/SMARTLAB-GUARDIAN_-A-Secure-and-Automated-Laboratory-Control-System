#include<LPC21xx.h>
#include "types.h"
#include "delay.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "kpm.h"
#include "kpm_defines.h"
#include "rtc.h"
#include "rtc_defines.h"
#include "password.h"
#include "time_edit.h"
#include "tsop.h"
#include "interrupts0and1.h"
// Global flags used to identify external interrupt events and RTC display status.
u32 extint0_flag;
u32 extint1_flag;
u32 rtc_flag;

// External variables containing the configured laboratory access time boundaries.
extern u32 st_hour,st_min,en_hour,en_min;

// Variables used to store RTC time and date information.
s32 hour,min,sec,date,month,year,day;

// Enumeration representing the days of the week.
enum days{SUN,MON,TUE,WED,THU,FRI,SAT};

// Function to validate password and laboratory access time.
int Lab_access()
{
  // Verify the entered password.
  if(check_pwd()==1)
	{
       // Check whether the current time falls within the permitted access period.
       if(time_boundary_check()==1)
       {
 		 return 1;
		 }
	  else
		{
 		 return 0;
	    }
	}
  else
  {
     return 0;
    } 
}


int main()
{
  // Variables used for RC5 remote data and device status tracking.
  u32 addr,command,toggle,d1=0,d2=0;

  // Initialize the LCD, keypad, RTC, external interrupts and RC5 receiver.
   InitLCD();
   InitKPM();
   RTC_Init();
   Init_interrupt();
   init_RC5();

   // Configure the initial RTC date and day.
   SetRTCTimeInfo(10,0,0);
   SetRTCDateInfo(23,11,2026);
   SetRTCDay(MON);

   // Configure device control pins and buzzer pin as GPIO outputs.
   IODIR0|=1<<D1_LED | 1<<D2_LED;
 	 IOSET0=1<<D1_LED | 1<<D2_LED;
 	 IODIR0|=1<<BUZZ;
 	 IOCLR0=1<<BUZZ;

  // Continuously validate password and permitted access time.
 while(1)
 {
   if(Lab_access()==1)
   {
     // Display access approval message after successful validation.
    delay_ms(500);
 	  CmdLCD(CLEAR_LCD);
 	  CmdLCD(GOTO_LINE1_POS0);
 	  StrLCD("Access Approved");
 	  break;
   }
   else
   {
   // Display access denial message when validation fails.
   delay_ms(500);
   CmdLCD(CLEAR_LCD);
 	 CmdLCD(GOTO_LINE1_POS0);
 	 StrLCD("Access Denied");
 	 delay_ms(500);
 	 CmdLCD(CLEAR_LCD);
   }
  }

   // Display the welcome message after successful laboratory access.
   delay_ms(500);
   CmdLCD(CLEAR_LCD);
   CmdLCD(GOTO_LINE1_POS0);
   StrLCD("Welcome to Lab");
   delay_s(1);
   CmdLCD(CLEAR_LCD);

   // Read the initial RTC time, date and day information.
   GetRTCTimeInfo(&hour,&min,&sec);
   GetRTCDateInfo(&date,&month,&year);
   GetRTCDay(&day);
	
	
// Label used to return to the RTC display section.
  Time: rtc_flag=0;

  // Main control loop for RTC display, interrupts and remote-operated devices.
   while(1)
  {
	// Display RTC information while the RTC display flag is cleared.
	if(rtc_flag==0)
	{
	 DisplayRTCTime(HOUR,MIN,SEC);
	 DisplayRTCDate(date,month,year);
	 DisplayRTCDay(day);
	}

    // Handle the external RTC interrupt(0) event.
    if(extint0_flag==1)
	{
	  // Clear the interrupt flag after detecting the event.
 	  extint0_flag=0;

	  // Invoke the menu operation.
 	  Menu();

	  // Clear the LCD and return to the RTC display section.
 	  CmdLCD(CLEAR_LCD);
 	   goto Time;
	  }

	 // Handle the external emergency interrupt(1) event.
	 if(extint1_flag==1)
	  {
		// Clear the emergency interrupt flag.
		extint1_flag=0;

		// Display the emergency notification on LCD.
		CmdLCD(CLEAR_LCD);
 	  CmdLCD(GOTO_LINE1_POS0);
 	  StrLCD("EMERGENCY");
 	  CmdLCD(GOTO_LINE2_POS0);
 	  StrLCD("Devices Off"); 

	  // Switch OFF both controlled devices.
 	  IOSET0=1<<D1_LED | 1<<D2_LED;

	  // Activate the buzzer to indicate an emergency event.
 	  IOSET0=1<<BUZZ;
 	  delay_s(3);

	  // Deactivate the buzzer after the alert interval of 3 sec.
 	  IOCLR0=1<<BUZZ;

		// Display the updated OFF status of both devices.
		 CmdLCD(CLEAR_LCD);
 	  CmdLCD(GOTO_LINE1_POS0);
 	  StrLCD("Device 1 - OFF");
 	  CmdLCD(GOTO_LINE2_POS0);
 	  StrLCD("Device 2 - OFF"); 
 	   delay_s(1);

		 // Clear the LCD and return to the RTC display section.
		 CmdLCD(CLEAR_LCD);
		 goto Time;
		} 

// Check whether the current time is within the permitted laboratory access period.
if(time_boundary_check()==1)
  {
	// Read the RC5 remote control data when a valid command is received.
	if(readrc5(&addr,&command,&toggle))
	{
	   // Set the RTC flag to suspend the normal RTC display.
 	   rtc_flag=1;

		// Execute the operation corresponding to the received remote command.
 		switch(command)
		{

		  // Switch ON Device 1.
		  case 1: IOCLR0=(1<<D1_LED);
		          d1=1;    
 		          break;

		  // Switch OFF Device 1.
		  case 2: IOSET0=(1<<D1_LED);
		          d1=0;
 		          break;

		  // Switch ON Device 2.
		  case 3: IOCLR0=(1<<D2_LED);
		          d2=1;
 		          break;

		  // Switch OFF Device 2.
		  case 4: IOSET0=(1<<D2_LED);
		          d2=0;
 		          break;
		 }
		         
		 // Update the LCD with the current status of both devices.
 				 CmdLCD(CLEAR_LCD);
 			   CmdLCD(GOTO_LINE1_POS0);

		 // Display Device 1 status based on its software state variable.
 		 if(d1==1)
		 
 			 StrLCD("Device 1 - ON");
			 
		 else
 			 StrLCD("Device 1 - OFF");
			   	
			// Display Device 2 status based on its software state variable.
				CmdLCD(GOTO_LINE2_POS0);
		if(d2==1)
			StrLCD("Device 2 - ON");
		else		  
			StrLCD("Device 2 - OFF");
     }
	}
else
{
 // Laboratory access is restricted outside the configured time boundary.

   // Switch OFF both devices and reset their software status variables.
   IOSET0=(1<<D1_LED) | (1<<D2_LED);
     d1=0;
	   d2=0;

   // Display the laboratory closure notification.
  				CmdLCD(CLEAR_LCD);
				  CmdLCD(GOTO_LINE1_POS0);
				  StrLCD("Out of time");
				  CmdLCD(GOTO_LINE2_POS0);
				  StrLCD("LAB CLOSED");
				  delay_s(2);
				  CmdLCD(CLEAR_LCD);

   // Wait until the permitted laboratory access period begins again.
while(time_boundary_check()==0)	
	{
	   // Continue displaying RTC information while laboratory access is restricted.
 	   DisplayRTCTime(HOUR,MIN,SEC);
 	   DisplayRTCDate(date,month,year);
 	   DisplayRTCDay(day);				  
	   }	  
				  }
 }
 }
