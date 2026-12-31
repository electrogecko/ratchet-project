// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DAFB4 D_001DAFB0 D_001DAFB8 D_001DAF10
extern int D_001DAFB0, D_001DAFB4, D_00240484;
extern float D_001DAFB8;
extern char *D_001DAF10[2];
extern unsigned char D_001A5A47[];
extern void fontPrintCenteredScaledAlt_Metropolis(int, int, unsigned int, char *, int, float);

void func_0053EDC8(int *xPtr, int *yPtr)
{
    /* The match setup caller passes both dimensions. Only X is read. */
    unsigned int color = ((unsigned int)D_001DAFB0 << 24) | 0x66CCFFU;
    int next = D_001DAFB0 + D_001DAFB4 * 2;
    D_001DAFB0 = next;
    if (next < 0x20)
    {
        D_001DAFB4 = 1;
    }
    else if (next > 0x80)
    {
        D_001DAFB4 = -1;
    }
    fontPrintCenteredScaledAlt_Metropolis(*xPtr, (int)(D_001DAFB8 * (float)D_00240484), color, D_001DAF10[D_001A5A47[0]], -1, 1.2f);
}
