// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DAF2C D_001DAF28 D_001DAF30 D_001DAF10
extern int D_001DAF28, D_001DAF2C, D_00240480, D_00240484;
extern float D_001DAF30;
extern char *D_001DAF10[2];
extern unsigned char D_001A5A47[];
extern void fontPrintCenteredScaledAlt_Metropolis(int, int, unsigned int, char *, int, float);

void levelLoadDrawPulsingLoadingText_Metropolis(void)
{
    unsigned int color = ((unsigned int)D_001DAF28 << 24) | 0x66CCFFU;
    int x = D_00240480 >> 1;
    int next = D_001DAF28 + D_001DAF2C * 2;
    D_001DAF28 = next;
    if (next < 0x20)
    {
        D_001DAF2C = 1;
    }
    else if (next > 0x80)
    {
        D_001DAF2C = -1;
    }
    fontPrintCenteredScaledAlt_Metropolis(x, (int)(D_001DAF30 * (float)D_00240484), color, D_001DAF10[D_001A5A47[0]], -1, 1.2f);
}
