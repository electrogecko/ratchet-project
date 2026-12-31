extern int D_1A4560[];
extern unsigned char D_002484F8;
extern int D_00240578, D_0024057C, D_002484F4;
extern void (*D_3B6AB8[])(void);

void modeOverlayDispatchCurrentState_Metropolis(void)
{
    int old;

    if (D_1A4560[91] || (D_1A4560[2] == 2 && D_1A4560[4]) || D_1A4560[9] > 0)
        D_002484F8 = 1;

    /* When both requests are pending, state 22 takes precedence. */
    old = D_00240578;
    if (D_0024057C & 128) {
        D_00240578 = 24;
        D_0024057C = (D_0024057C & ~128) | 64;
    }
    if (D_0024057C & 256) {
        D_00240578 = 22;
        D_0024057C = (D_0024057C & ~256) | 64;
    }

    D_3B6AB8[D_00240578]();
    D_002484F4++;
    if (D_00240578 != old)
        D_002484F4 = 0;
}
