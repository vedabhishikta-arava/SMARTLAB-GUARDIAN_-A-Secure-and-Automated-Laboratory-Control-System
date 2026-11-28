//delay.c
#include"types.h"

/*---------------------------------------------------
  Function : delay_us()

  Purpose  : Generates a delay in microseconds.
---------------------------------------------------*/
void delay_us(unsigned int dlyus)
{
 //Generate delay using a software loop
 for(dlyus*=12;dlyus>0;dlyus--);
 }

/*---------------------------------------------------
  Function : delay_ms()

  Purpose  : Generates a delay in milliseconds.
---------------------------------------------------*/
void delay_ms(unsigned int dlyms)
{
 //Generate delay using a software loop
 for(dlyms*=12000;dlyms>0;dlyms--);
 }

/*---------------------------------------------------
  Function : delay_s()

  Purpose  : Generates a delay in seconds.
---------------------------------------------------*/
void delay_s(unsigned int dlys)
{
  //Generate delay using a software loop
  for(dlys*=12000000;dlys>0;dlys--);
  }
