#define HOST_TEST
#include "fill.c"
#include <stdio.h>
#include <assert.h>
int main(void){
    unsigned char expected[]={254,252,248,240,224,192,128,0,128,192,224,240,248,252,254,255};
    int i;
    render();
    for(i=0;i<=640;i++){
        assert(P1==expected[i/20%16]);
        if(i==640) break;
        timer0();
        assert(TH0==60 && TL0==176);
    }
    puts("PASS 640 ticks, 32 frames");
    return 0;
}
