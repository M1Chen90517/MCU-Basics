#define HOST_TEST
#include "pattern.c"
#include <stdio.h>
#include <assert.h>
int main(void){
    unsigned char on[]={129,66,36,24,0,24,60,126,255,0,24,60,231,255,0};
    int j,i,m;
    for(j=1;j<=3;j++){
        m=j%3;
        P3=7-(1<<m);
        timer0(); timer0(); assert(mode!=m);
        P3=0; timer0(); timer0(); timer0(); assert(mode!=m);
        P3=7-(1<<m);
        timer0(); timer0(); timer0();
        assert(mode==m && ticks==0);
        for(i=0;i<500;i++){
            assert(P1==255-on[m*5+i/50%5]);
            timer0();
        }
    }
    puts("PASS 1500 ticks plus short and simultaneous keys");
    return 0;
}
