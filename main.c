#include <reg51.h>
/* Classic 12T 8051 @ 12 MHz. Timer 0 mode 1, approximately 10 ms. */
unsigned char pattern(unsigned char mode, unsigned char phase)
{
    unsigned char bit0 = (unsigned char)(1u << phase);
    unsigned char mirror = 0x80u >> phase;
    switch (mode) {
        case 0: return bit0;
        case 1: return mirror;
        case 2: return bit0 | mirror;
        case 3: return (phase & 1) ? 0x55 : 0xaa;
        default: return (unsigned char)((2u << phase) - 1u);
    }
}

void main(void)
{
    unsigned char mode=0, phase=0, ticks=0;
    unsigned char last=31, stable=31, repeats=0, keys;
    P3 |= 0x1f;
    P1 = 0xfe;
    TMOD = (TMOD & 0xf0) | 1;
    for (;;) {
        TH0 = 0xd8;
        TL0 = 0xf0;
        TF0 = 0;
        TR0 = 1;
        while (!TF0) {}
        TR0 = 0;
        keys = P3 & 31;
        if (keys != last) {
            last = keys;
            repeats = 1;
        } else if (repeats < 3) {
            ++repeats;
            if (repeats == 3 && stable != keys) {
                stable = keys;
                switch (keys) {
                    case 30: mode=0; break;
                    case 29: mode=1; break;
                    case 27: mode=2; break;
                    case 23: mode=3; break;
                    case 15: mode=4; break;
                    default: break;
                }
                if (keys==30 || keys==29 || keys==27 || keys==23 || keys==15) {
                    phase=0;
                    ticks=0;
                }
            }
        }
        P1 = (unsigned char)~pattern(mode,phase);
        if (++ticks == 20) {
            ticks=0;
            phase=(phase+1)&7;
        }
    }
}
