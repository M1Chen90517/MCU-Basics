/* Classic 8051: active-low LEDs, P1.0 first */
#ifdef HOST_TEST
static unsigned char P1,TH0,TL0;
#define ISR
#else
#include <reg51.h>
#define ISR interrupt 1
#endif
static unsigned char phase=0, ticks=0;
static void render(void)
{
    unsigned char lit=phase<8 ? phase+1 : 15-phase;
    P1=(unsigned char)(0xffU<<lit);
}
void timer0(void) ISR
{
    TH0=0x3c;
    TL0=0xb0;
    if (++ticks==20) {
        ticks=0;
        phase=(phase+1)&15;
        render();
    }
}
#ifndef HOST_TEST
void main(void)
{
    render();
    TMOD=(TMOD & 0xf0)|1;
    TH0=0x3c;
    TL0=0xb0;
    ET0=1;
    EA=1;
    TR0=1;
    while(1) {}
}
#endif
