//interrupts0and1.h

//External Interrupt 0 defines - RTC Edit
#define EINT0_PIN_0_1 0//P0.1
#define EINT0_PIN_FUNC 0x0000000C
#define EINT0_VIC_CHNO 14

//External Interrupt 1 defines - Buzzer
#define EINT1_PIN_0_3 0//P0.3
#define EINT1_PIN_FUNC 0x000000C0
#define EINT1_VIC_CHNO 15

//GPIO pin defines for output devices
#define BUZZ 25//P1.25
#define D1_LED 5
#define D2_LED 6

//Interrupt service routine function declarations
void eint0_isr(void) __irq;
void eint1_isr(void) __irq;