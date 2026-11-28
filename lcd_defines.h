//lcd_defines.h

//HD44780 LCD command definitions
#define CLEAR_LCD            0x01 //Clear display
#define RET_CUR_HOME         0x02 //Return cursor to home position
#define SHIFT_CUR_RIGHT      0x06 //Shift cursor to the right
#define SHIFT_CUR_LEFT       0x07 //Shift cursor to the left
#define DSP_OFF              0x08 //Turn display OFF
#define DSP_ON_CUR_OFF       0x0c //Turn display ON and cursor OFF
#define DSP_ON_CUR_ON        0x0E //Turn display ON and cursor ON
#define DSP_ON_CUR_BLINK     0x0F //Turn display ON with blinking cursor
#define SHIFT_DISP_LEFT      0x10 //Shift entire display to the left
#define SHIFT_DISP_RIGHT     0x14 //Shift entire display to the right
#define MODE_8BIT_1LINE      0x30 //8-bit mode, 1-line display
#define MODE_4BIT_1LINE      0x20 //4-bit mode, 1-line display
#define MODE_8BIT_2LINE      0x38 //8-bit mode, 2-line display
#define MODE_4BIT_2LINE      0x28 //4-bit mode, 2-line display
#define GOTO_LINE1_POS0      0x80 //Move cursor to first line, position 0
#define GOTO_LINE2_POS0      0xC0 //Move cursor to second line, position 0
#define GOTO_LINE3_POS0      0x94 //Move cursor to third line, position 0
#define GOTO_LINE4_POS0      0xD4 //Move cursor to fourth line, position 0
#define GOTO_CGRAM_START     0x40 //Set address to the beginning of CGRAM

//LCD connection pin definitions
#define LCD_DATA 8//@P0.8 to P0.15 - LCD data pins
#define LCD_RS   16//@P0.16 - Register Select pin
#define LCD_RW   18//@P0.17 - Read/Write pin
#define LCD_EN   17//@P0.18 - Enable pin
