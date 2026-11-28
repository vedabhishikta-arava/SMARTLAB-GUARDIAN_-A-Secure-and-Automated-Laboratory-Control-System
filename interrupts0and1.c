#include<LPC21xx.h>
#include "lcd.h"
#include "kpm.h"
#include "lcd_defines.h"
#include "kpm_defines.h"
#include "delay.h"
#include "types.h"
#include "defines.h"
#include "time_edit.h"
#include "interrupts0and1.h"

void Menu(void);
extern u32 st_hour,st_min,en_hour,en_min,extint0_flag,extint1_flag;

/*---------------------------------------------------
  Function : Init_interrupt()

  Purpose  : Configures and enables external interrupts
             EINT0 and EINT1 using the VIC.
---------------------------------------------------*/
void Init_interrupt(void)
{
  // Configure P0.1 and P0.3 pins for external interrupt functions.
  PINSEL0&= ~((3<<(1*2)) | (3<<(3*2)));//2,3
  PINSEL0 |= EINT0_PIN_FUNC | EINT1_PIN_FUNC;
  
  // Configure EINT0 in the VIC.
  VICVectCntl0=(1<<5)|EINT0_VIC_CHNO;
  VICVectAddr0=(unsigned)eint0_isr;

  // Configure EINT1 in the VIC.
  VICVectCntl1=(1<<5)|EINT1_VIC_CHNO;
  VICVectAddr1=(unsigned)eint1_isr;

  // Enable EINT0 and EINT1 interrupt channels in the VIC.
  VICIntEnable=1<<EINT0_VIC_CHNO | 1<<EINT1_VIC_CHNO;

  // Configure both external interrupts for edge-sensitive triggering.
  EXTMODE=(1<<0) | (1<<1);

}

/*---------------------------------------------------
  Function : eint0_isr()

  Purpose  : Interrupt service routine for EINT0.
             Sets the external interrupt 0 flag for
             further processing in the main program.
---------------------------------------------------*/
void eint0_isr(void) __irq
{
  // Set the EINT0 flag to indicate interrupt occurrence.
  extint0_flag=1;
  // Clear the EINT0 interrupt flag.
  EXTINT=1<<0;
  // Signal the VIC that interrupt processing is complete.
  VICVectAddr=0;
}

/*---------------------------------------------------
  Function : eint1_isr()

  Purpose  : Interrupt service routine for EINT1.
             Sets the emergency interrupt flag for
             further processing in the main program.
---------------------------------------------------*/
void eint1_isr(void) __irq
{
  // Set the EINT1 flag to indicate emergency interrupt occurrence.
  extint1_flag=1;
  // Clear the EINT1 interrupt flag.
  EXTINT=1<<1;
  // Signal the VIC that interrupt processing is complete.
  VICVectAddr=0;
}

/*---------------------------------------------------
  Function : Menu()

  Purpose  : Displays the configuration menu and
             allows the user to select RTC editing,
             laboratory time editing or exit.
---------------------------------------------------*/
void Menu(void)
{
  u32 op=0;

  // Display the menu options on the LCD.
edit:
  CmdLCD(CLEAR_LCD);
  CmdLCD(GOTO_LINE1_POS0);
  StrLCD("1.RTC Edit");
  CmdLCD(GOTO_LINE2_POS0);
  StrLCD("2.LabTime Edit");
  CmdLCD(GOTO_LINE1_POS0 + 10);
  StrLCD("3.Exit");

  // Read the user's menu selection through the keypad.
  op=KeyScan();
  op=op-48;
  
  // Invoke RTC editing when option 1 is selected.
  if(op==1)
  {
    RTC_edit();
    goto  edit;
  }

  // Invoke laboratory time editing when option 2 is selected.
  if(op==2)
  {
    Lab_time_edit(&st_hour,&st_min,&en_hour,&en_min);
    goto edit;
  }

  // Return to the calling function when Exit is selected.
  if(op==3)
  {
    return;
  }
}
