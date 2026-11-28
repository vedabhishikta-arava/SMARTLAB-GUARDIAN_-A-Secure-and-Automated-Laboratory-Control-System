#include <string.h>
#include "types.h"
#include "delay.h"
#include "password.h"

#include "lcd.h"
#include "kpm.h"

#include "lcd_defines.h"

/*---------------------------------------------------
  Function : Password()

  Purpose  : Reads a numeric password from the keypad,
             displays the entered digits as '*' and
             stores the actual password in the array.
---------------------------------------------------*/
void Password(u8 *pass)
{
	u8 key,i=0;
	while(1)
	{
		//Read the pressed keypad key
		key=KeyScan();

		//Wait until the pressed key is released
		while(ColScan()==0);		

		//Check whether the pressed key is a digit
		if((key>='0') && (key<='9'))
		{
			//Store the actual digit in the password array
			pass[i]=key;

			//Display the entered digit temporarily
			CmdLCD(0xc0+i);
			CharLCD(key);

			//Delay before masking the entered digit
			delay_ms(100);

			//Replace the displayed digit with '*'
			CmdLCD(0xc0+i);
			CharLCD('*');
			i++;
		}

		//Check whether '*' key is pressed for deleting the last digit
		else if(key=='*')
		{
			//Move cursor one position backward and clear the character
			CmdLCD(0x10);
			CharLCD(' ');
			CmdLCD(0x10);
			i--;			
		}

		//Check whether '#' key is pressed to finish password entry
		else if(key=='#')
		{
			//Terminate the password string with null character
			pass[i]='\0';
			break;
		}
	}
}
