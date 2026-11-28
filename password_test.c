#include "kpm.h"
#include <LPC21xx.h>
#include "defines.h"
#include "lcd_defines.h"
#include "lcd.h"
#include "password.h"
#include <string.h>

int check_pwd(void);

// Buffer to store the password entered by the user.
u8 pwd[5];

/*---------------------------------------------------
  Function : check_pwd()

  Purpose  : Accepts a four-digit password through
             the keypad and verifies it against the
             predefined password.
  
  Returns  :
      1 - Password matches.
      0 - Password does not match.
---------------------------------------------------*/
int check_pwd()
{
    // Display the password entry prompt.
    StrLCD("->4Digit PIN");

    // Continuously accept and validate the entered password.
	while(1)
    {
        // Move the LCD cursor to the second line.
        CmdLCD(GOTO_LINE2_POS0);

        // Read the password entered through the keypad.
        Password(pwd);

        // Compare the entered password with the predefined password.
        if((strcmp((const u8 *)pwd,"1234"))==0)
        {
            // Display password verification success message.
            CmdLCD(CLEAR_LCD);
            StrLCD("PWD MATCH");

            // Return 1 when the password is correct.
			return 1;
        }
        else
        {
            // Display password verification failure message.
            CmdLCD(CLEAR_LCD);
            StrLCD("PWD FAIL");

            // Return 0 when the password is incorrect.
			return 0;
        }
    }
}
