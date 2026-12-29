#ifdef HOST_TEST
#define ISR
#define code
static unsigned char P1,P3,TH0,TL0;
#else
#include <reg51.h>
#define ISR interrupt 1
#endif
static unsigned char code lights[3][5]={
    {126,189,219,231,255},
    {231,195,129,0,255},
    {231,195,24,0,255}
};
static unsigned char mode=0, frame=0, ticks=0, last=7, same=0;
void timer0(void) ISR
{
    unsigned char raw;
    TH0=0xd8;
    TL0=0xf0;
    raw=P3&7;
    if(raw!=last){last=raw;same=1;}
    else if(same<3) ++same;
    if(same==3 && (raw==6 || raw==5 || raw==3)){
        unsigned char target=raw==6?0:(raw==5?1:2);
        if(mode!=target){
            mode=target;
            ticks=frame=0;
            P1=lights[mode][0];
            return;
        }
    }
    if(++ticks==50){
        ticks=0;
        if(++frame==5) frame=0;
        P1=lights[mode][frame];
    }
}
#ifndef HOST_TEST
void main(void)
{
    P3|=7;
    P1=lights[0][0];
    TMOD=(TMOD&0xf0)|1;
    TH0=0xd8;
    TL0=0xf0;
    ET0=EA=TR0=1;
    while(1){}
}
#endif
