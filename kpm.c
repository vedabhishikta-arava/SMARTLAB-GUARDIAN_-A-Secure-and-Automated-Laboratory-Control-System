//kpm.c

#include <LPC21xx.h>
#include "types.h"
#include "defines.h"
#include "kpm_defines.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "delay.h"

//Lookup table containing the keypad characters
u8 kpmLUT[4][4]=
{

	{'7','8','9','A'},

	{'4','5','6','B'},

	{'1','2','3','C'},

	{'*','0','#','D'}
};

/*---------------------------------------------------
  Function : InitKPM()

  Purpose  : Initializes the keypad row and column pins.
---------------------------------------------------*/
void InitKPM(void)
{

  //Configure all row lines as outputs and ground them

  WRITENIBBLE(IODIR1,ROW0,15);	

	//Configure all column lines as inputs

	//Set default input lines to high

}	

/*---------------------------------------------------
  Function : ColScan()

  Purpose  : Checks whether any keypad column is pressed.
---------------------------------------------------*/
u8 ColScan(void)
{

	u8 t;

	//Check whether any column line is pulled low
	t=(READNIBBLE(IOPIN1,COL0)<15)?0:1;

	return t; 
}

/*---------------------------------------------------
  Function : RowCheck()

  Purpose  : Identifies the row in which a key is pressed.
---------------------------------------------------*/
u8 RowCheck(void)
{
	u8 r;

	for(r=0;r<4;r++)
	{
		//Ground one row at a time

		//Keep the remaining rows high

		WRITENIBBLE(IOPIN1,ROW0,~(1<<r));

		//Check whether a key is pressed in the selected row

		if(!ColScan())

			break;

	}

  //Re-initialize all rows as ground

  WRITENIBBLE(IOPIN1,ROW0,0);

  return r; 	

}

/*---------------------------------------------------
  Function : ColCheck()

  Purpose  : Identifies the column in which a key is pressed.
---------------------------------------------------*/
u8 ColCheck(void)
{
	u8 c;

	for(c=0;c<4;c++)
	{ 
	  //Check each column for a low signal
	  if(READBIT(IOPIN1,COL0+c)==0)
	     break;
	}
	return c;

}

/*---------------------------------------------------
  Function : KeyScan()

  Purpose  : Scans the keypad and returns the pressed key.
---------------------------------------------------*/
u8 KeyScan(void)
{

	 u8 r,c,keyV;	 

   //Wait until a key is pressed

   while(ColScan());

   //Identify the row in which the key is pressed

   r=RowCheck();

   //Identify the column in which the key is pressed

   c=ColCheck();

   //Get the corresponding key value from the lookup table

   keyV=kpmLUT[r][c];

   //Provide debounce delay
	delay_ms(100);

   return keyV;	

}

/*---------------------------------------------------
  Function : ReadNum()

  Purpose  : Reads a number from the keypad until '#' is pressed.
---------------------------------------------------*/
u32 ReadNum(void)

{

	u32 keyV,sum=0;

	while(1)

	{

		//Read the pressed keypad key
		keyV=KeyScan();

		//Provide delay and wait for key release
		delay_ms(100);
		while(ColScan()==0);

		//Check whether the pressed key is a digit
		if((keyV>='0') && (keyV<='9'))

		{

			//Append the new digit to the number
			sum=(sum*10)+(keyV-'0');

			//Display the entered number on the second LCD line
			CmdLCD(GOTO_LINE2_POS0);

			U32LCD(sum);


		}

		//Check whether C key is pressed for deleting the last digit
		else if(keyV=='C')

			{

				//Move cursor one position backward and clear the character
				CmdLCD(0x10);
				CharLCD(' ');
				CmdLCD(0X10);

				//Remove the last digit from the number
				sum/=10;
			}

       //Terminate number entry when '#' is pressed
       else if(keyV=='#')
	       break;

		}


	return sum;

}


/*---------------------------------------------------
  Function : ReadNum2()

  Purpose  : Reads a number through the keypad and stores
             the last pressed key using pointer arguments.
---------------------------------------------------*/
void ReadNum2(u32 *num,u8 *lastKey)
{

	while(1)
	{
		//Read the pressed key and store it through the pointer
		*lastKey=KeyScan();

		//Provide delay and wait for key release
		delay_ms(100);
			while(ColScan()==0);

		//Check whether the pressed key is a digit
		if((*lastKey>='0') && (*lastKey<='9'))
		{
			//Append the digit to the number
			*num=(*num * 10)+(*lastKey-'0');

			//Display the updated number on the LCD
			CmdLCD(GOTO_LINE2_POS0);
			U32LCD(*num);
		}

		//Check whether * key is pressed for deleting the last digit
		else if(*lastKey=='*')
			{
				//Move cursor backward and clear the last displayed character
				CmdLCD(0x10);
				CharLCD(' ');
				CmdLCD(0x10);

				//Remove the last digit from the number
				*num/=10;
			}

		//Terminate number entry when '#' is pressed
		else if(*lastKey=='#')
	       break;

		}

	}
