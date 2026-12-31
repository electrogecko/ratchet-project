// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8

extern int D_002405E8, D_002415F0;
extern int D_002591B4[];
extern unsigned char D_001A5A3D[];
extern float vaFastCosf_Metropolis(float);
extern int vaColorLerpFunc_Metropolis(int, int, float);
extern void vaFontSet_Metropolis(int);
extern char *vaUiMsgStringFunc_Metropolis(int);
extern void vaFontPrintFunc_Metropolis(float, float, float, long, char *, int, float, int, int, unsigned long, float, float);

void renderDrawNetworkWaitPulseText_Metropolis(void)
{
    if (D_002405E8 == 1) {
        int y = D_001A5A3D[0] ? 48 : 90;
        float phase = (D_002591B4[0] % 100) / 50.f - 1.f;
        int color, font;

        if (phase < -1.f)
            phase = -1.f;
        if (phase > 1.f)
            phase = 1.f;

        color = vaColorLerpFunc_Metropolis(
            0x7fe0e0e0, 0x5f66ccff, (vaFastCosf_Metropolis(phase * 3.14159265f) + 1.f) * .5f);
        font = D_002415F0;
        vaFontSet_Metropolis(0);
        vaFontPrintFunc_Metropolis(
            480.f, y, 1.f, color, vaUiMsgStringFunc_Metropolis(580), -1,
            1.f, 2, 1, 0x80000000UL, 1.f, 1.f);
        vaFontSet_Metropolis(font);
    }
}
