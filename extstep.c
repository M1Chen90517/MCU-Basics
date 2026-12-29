/* One clean falling edge per action, both interrupts at default priority. */
#ifdef HOST_TEST
static unsigned char P0;
#define code
#define IRQ(n)
#else
#include <reg51.h>
#define IRQ(n) interrupt n
#endif
static unsigned char code glyph[]={63,6,91,79,102,109,125,7,127,111};
static volatile unsigned char digit=0;
void increment(void) IRQ(0)
{
    digit=(digit==9)?0:digit+1;
    P0=glyph[digit];
}
void decrement(void) IRQ(2)
{
    digit=(digit==0)?9:digit-1;
    P0=glyph[digit];
}
#ifndef HOST_TEST
void main(void)
{
    P0=glyph[0];
    P3 |= 0x0c;
    IT0=1;
    IT1=1;
    EX0=1;
    EX1=1;
    EA=1;
    while(1) {}
}
#endif
