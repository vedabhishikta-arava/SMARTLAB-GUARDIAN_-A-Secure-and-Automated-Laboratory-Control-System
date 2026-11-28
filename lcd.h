//lcd.h

#include "types.h"

//Function declarations for LCD initialization and data transfer
void WriteLCD(u8 byte);       //Send a byte to the LCD
void CmdLCD(u8 cmd);          //Send a command to the LCD
void InitLCD(void);           //Initialize the LCD

//Function declarations for displaying characters and strings
void CharLCD(u8 asciiVal);    //Display a single character
void StrLCD(s8 *);            //Display a string

//Function declarations for displaying numeric values
void U32LCD(u32);             //Display an unsigned integer
void S32LCD(s32);             //Display a signed integer
void F32LCD(f32,u8 nDP);      //Display a floating-point number with specified decimal places

//Function declaration for creating custom LCD characters
void BuildCGRAM(const u8 *p,u8 nBytes);
