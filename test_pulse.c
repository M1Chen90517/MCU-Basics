#define HOST_TEST
#include "pulse.c"
#include <assert.h>
#include <stdio.h>
int main(void){
    int i,k,rises=0;
    for(k=0;k<40;k++){
        button=0;
        for(i=0;i<k;i++){timer0();assert(!out_pin);}
        button=1;timer0();assert(!out_pin);
    }
    button=0;
    for(i=1;i<=4039;i++){
        int old=out_pin;
        timer0();
        assert(out_pin==(i>=40 && i%2==0));
        if(!old && out_pin)rises++;
    }
    assert(rises==2000);
    timer0();assert(out_pin);
    button=1;timer0();assert(!out_pin);
    puts("PASS 40 short pulse lengths, 2000 rising edges and stop");
    return 0;
}
