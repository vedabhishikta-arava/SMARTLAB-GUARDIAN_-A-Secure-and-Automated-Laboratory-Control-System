//rtc_defines.h

//Calculate integer part of RTC prescaler value
#define PREINT_VAL  ((int) ((PCLK / 32768) - 1))

//Calculate fractional part of RTC prescaler value
#define PREFRAC_VAL (PCLK -((PREINT_VAL + 1) * 32768))

//RTC control register bit definitions
#define RTC_ENABLE (1<<0)  //Enable RTC

#define RTC_RESET (1<<1)   //Reset RTC

#define RTC_CLKSRC  (1<<4) //Select external RTC clock source
