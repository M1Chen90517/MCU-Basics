/* Logic-only example. External driver input on P1.0, button on P3.2. */
#ifdef HOST_TEST
#define ISR
static unsigned char out_pin,button;
#else
#include <reg51.h>
#define ISR interrupt 1
sbit out_pin=P1^0;
sbit button=P3^2;
#endif
static unsigned char streak,enabled;
void timer0(void) ISR
{
    if(button){
        streak=0;
        enabled=0;
    } else if(streak<40){
        if(++streak==40) enabled=1;
    }
    if(enabled) out_pin=!out_pin;
    else out_pin=0;
}
#ifndef HOST_TEST
void main(void){
    out_pin=0;
    button=1;
    TMOD=(TMOD&0xf0)|2;
    TH0=TL0=6;
    ET0=EA=TR0=1;
    while(1){}
}
#endif
