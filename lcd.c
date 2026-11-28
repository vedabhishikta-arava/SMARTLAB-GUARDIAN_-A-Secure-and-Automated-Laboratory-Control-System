//lcd.c
#include <LPC21xx.h>
#include "lcd_defines.h"
#include "defines.h"
#include "types.h"
#include "delay.h"

/*---------------------------------------------------
  Function : WriteLCD()

  Purpose  : Sends an 8-bit command or data byte to the LCD.
---------------------------------------------------*/
void WriteLCD(u8 byte)
{
	//Select write operation
	IOCLR0=1<<LCD_RW;

	//Place the byte on LCD data pins D0 to D7
	WRITEBYTE(IOPIN0,LCD_DATA,byte);

	//Generate a high-to-low enable pulse to latch the byte
	IOSET0=1<<LCD_EN;
	delay_us(1);
	IOCLR0=1<<LCD_EN;

	//Allow LCD time to process the byte
	delay_ms(2);
}

/*---------------------------------------------------
  Function : CmdLCD()

  Purpose  : Sends a command instruction to the LCD.
---------------------------------------------------*/
void CmdLCD(u8 cmd)
{
	//Select command register
	IOCLR0=1<<LCD_RS;

	//Send the command to the LCD
	WriteLCD(cmd);
}

/*---------------------------------------------------
  Function : InitLCD()

  Purpose  : Configures the LCD pins and initializes the LCD.
---------------------------------------------------*/
void InitLCD(void)
{
	//Configure LCD connection pins as GPIO outputs
	IODIR0|=(0xFF<<LCD_DATA)|(1<<LCD_RS)|
	        (1<<LCD_RW)|(1<<LCD_EN);

	//Wait for LCD power-on initialization
	delay_ms(15);

	//Send initialization sequence
	CmdLCD(0x30);
	delay_ms(4);
	delay_us(100);
	CmdLCD(0x30);
	delay_us(100);
	CmdLCD(0x30);

	//Configure LCD for 8-bit mode and 2-line display
	CmdLCD(MODE_8BIT_2LINE);

	//Turn display ON and cursor OFF
	CmdLCD(DSP_ON_CUR_OFF);

	//Clear LCD display
	CmdLCD(CLEAR_LCD);

	//Set cursor movement direction to right
	CmdLCD(SHIFT_CUR_RIGHT);
}

/*---------------------------------------------------
  Function : CharLCD()

  Purpose  : Displays a single character on the LCD.
---------------------------------------------------*/
void CharLCD(u8 asciiVal)
{
	//Select data register
	IOSET0=1<<LCD_RS;

	//Send character data to the LCD
	WriteLCD(asciiVal);
}

/*---------------------------------------------------
  Function : StrLCD()

  Purpose  : Displays a null-terminated string on the LCD.
---------------------------------------------------*/
void StrLCD(s8 *s)
{
	//Transmit each character until the null character is reached
	while(*s)
		CharLCD(*s++);
}

/*---------------------------------------------------
  Function : U32LCD()

  Purpose  : Displays an unsigned integer on the LCD.
---------------------------------------------------*/
void U32LCD(u32 n)
{
	s32 i=0;	u8 a[10];

	//Handle zero separately
	if(n==0)
	{
		CharLCD('0');
	}
  else
	{
		//Extract digits and store them in reverse order
		while(n>0)
		{
			a[i++]=(n%10)+48;
			n/=10;
		}

		//Display the digits in the correct order
		for(--i;i>=0;i--)
		{
			CharLCD(a[i]);
		}
	}		
}

/*---------------------------------------------------
  Function : S32LCD()

  Purpose  : Displays a signed integer on the LCD.
---------------------------------------------------*/
void S32LCD(s32 n)
{
	//Check whether the number is negative
	if(n<0)
	{
		//Display the negative sign
		CharLCD('-');
		n=-n;
	}

	//Display the number without its sign
	U32LCD(n);
}

/*---------------------------------------------------
  Function : F32LCD()

  Purpose  : Displays a floating-point number with the
             specified number of decimal places.
---------------------------------------------------*/
void F32LCD(f32 fn,u8 nDP)
{
   u32 n,i;

	 //Check whether the number is negative
	 if(fn<0.0)
	 {	 
		 //Display the negative sign
		 CharLCD('-');
		 fn=-fn;
	 }	 

   //Display the integer part of the number
   n=fn;
   U32LCD(n);

   //Display the decimal point
   CharLCD('.');

	 //Extract and display the required decimal digits
	 for(i=0;i<nDP;i++)
	 {
		fn=(fn-n) * 10;
		n=fn;
    CharLCD(n+48);		 
	 }		 
}

/*---------------------------------------------------
  Function : BuildCGRAM()

  Purpose  : Stores custom character pattern data in LCD CGRAM.
---------------------------------------------------*/
void BuildCGRAM(u8 *p,u8 nBytes)
{
	u32 i;

	//Set LCD address to the beginning of CGRAM
	CmdLCD(GOTO_CGRAM_START);

	//Select write operation and data register
	IOCLR0=1<<LCD_RW;
	IOSET0=1<<LCD_RS;

	//Write custom character pattern bytes into CGRAM
	for(i=0;i<nBytes;i++)
	{
		//Send each pattern byte to CGRAM
		WriteLCD(p[i]);
	}

	//Return LCD address to DDRAM
	CmdLCD(GOTO_LINE1_POS0);
}
