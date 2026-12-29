#define HOST_TEST
#include "extstep.c"
#include <stdio.h>
#include <assert.h>
int main(void){
    unsigned char a[]={192,249,164,176,153,146,130,248,128,144};
    int start,path,k,n;
    for(start=0;start<10;start++)
        for(path=0;path<256;path++){
            digit=start;
            n=start;
            for(k=0;k<8;k++){
                if(path&(1<<k)){increment();n++;}
                else {decrement();n+=9;}
                n%=10;
                assert(digit==n && P0==255-a[n]);
            }
        }
    puts("PASS 2560 paths, 20480 edges");
    return 0;
}
