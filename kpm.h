//kpm.h

#include "types.h"

//Function declarations for keypad initialization and scanning
void InitKPM(void);       //Initialize keypad

u8   ColScan(void);       //Check whether any keypad column is pressed

u8   RowCheck(void);      //Identify the row of the pressed key

u8   ColCheck(void);      //Identify the column of the pressed key

u8   KeyScan(void);       //Scan keypad and return the pressed key

//Function declarations for reading numeric input from keypad
u32  ReadNum(void);       //Read a number and return its value

void ReadNum2(u32 *,u8 *); //Read a number and store the last pressed key
