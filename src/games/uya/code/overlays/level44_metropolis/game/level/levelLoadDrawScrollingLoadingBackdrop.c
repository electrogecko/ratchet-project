// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8
// shelf-hoist-only: D_001DAF8C D_001DAF90 D_001DAF94 D_001DAF98 D_001DAF9C D_001DAFA0 D_001DAFA4 D_001DAFA8 D_001DAFAC D_001DDE00 D_001DDE04

extern int D_00240480, D_00240484, D_00248048;
extern float D_002496BC;
extern int D_001DDE04;
extern float D_001DDE00, D_001DAF8C, D_001DAF90;
extern float D_001DAF94, D_001DAF98, D_001DAF9C, D_001DAFA0;
extern float D_001DAFA4, D_001DAFA8, D_001DAFAC;
extern void vaVU0_addGSRegister_Metropolis(int reg, long value);
extern void vaDrawScreenOverlay_Metropolis(int r, int g, int b, int alpha);
extern void hudTextureDrawFrameQuadRotated_Metropolis(float x, float y, float w, float h, float angle, int u, int v, long tex);
extern double func_1321C8(float value);
extern int func_131C68(double a, double b);
extern double func_1316D8(double a, double b);
extern long vaGetEffectTex_Metropolis(int index);
extern void vaDrawSprite_Metropolis(float x, float y, float width, float height, int u, int v, int tw, int th, long color, long texture);

void levelLoadDrawScrollingLoadingBackdrop_Metropolis(void)
{
    float x, y, w, h, angle;
    double pos;
    register float delta __asm__("$f2");
    double zero;
    float width = (float)D_00240480;
    float pair = width * 2.0f;
    float half = (float)D_00240484 * 0.5f;

    if (!D_001DDE04) {
        D_001DDE00 = pair;
        D_001DDE04 = 1;
    }

    /* Test the absolute offset of each panel in order. The second
     * wrap uses the updated position of the first panel. */
    zero = 0;
    delta = D_001DAF90;
    D_001DAF8C += delta;
    D_001DDE00 += delta;
    pos = func_1321C8(D_001DAF8C);
    if (func_131C68(pos, zero) < 0)
        pos = func_1316D8(zero, pos);
    if (func_131C68(pos, func_1321C8(pair)) > 0)
        D_001DAF8C = D_001DDE00 + pair;
    pos = func_1321C8(D_001DDE00);
    if (func_131C68(pos, zero) < 0)
        pos = func_1316D8(zero, pos);
    if (func_131C68(pos, func_1321C8(pair)) > 0)
        D_001DDE00 = D_001DAF8C + pair;

    vaVU0_addGSRegister_Metropolis(8, 5);
    vaVU0_addGSRegister_Metropolis(66, 0x8000000044L);
    vaVU0_addGSRegister_Metropolis(71, 0x3004B);
    vaDrawSprite_Metropolis(D_001DAF8C, 0.0f, width, half,
                            0, 0, 256, 256, 0x69696969, vaGetEffectTex_Metropolis(45));
    vaDrawSprite_Metropolis(D_001DAF8C + width, 0.0f, width, half,
                            0, 0, 256, 256, 0x69696969, vaGetEffectTex_Metropolis(44));
    vaDrawSprite_Metropolis(D_001DAF8C, half, width, half,
                            0, 0, 256, 256, 0x69696969, vaGetEffectTex_Metropolis(47));
    vaDrawSprite_Metropolis(D_001DAF8C + width, half, width, half,
                            0, 0, 256, 256, 0x69696969, vaGetEffectTex_Metropolis(46));
    vaDrawSprite_Metropolis(D_001DDE00, 0.0f, width, half,
                            0, 0, 256, 256, 0x69696969, vaGetEffectTex_Metropolis(45));
    vaDrawSprite_Metropolis(D_001DDE00 + width, 0.0f, width, half,
                            0, 0, 256, 256, 0x69696969, vaGetEffectTex_Metropolis(44));
    vaDrawSprite_Metropolis(D_001DDE00, half, width, half,
                            0, 0, 256, 256, 0x69696969, vaGetEffectTex_Metropolis(47));
    vaDrawSprite_Metropolis(D_001DDE00 + width, half, width, half,
                            0, 0, 256, 256, 0x69696969, vaGetEffectTex_Metropolis(46));

    vaDrawScreenOverlay_Metropolis(0, 0, 0, (int)((D_002496BC * 0.5f + 0.5f) * 128.0f));
    {
        x = D_001DAF94 * D_00240480;
        y = D_001DAF98 * D_00240484;
        w = D_001DAF9C * D_00240480;
        h = D_001DAFA0 * D_00240484;
        vaDrawSprite_Metropolis(x, y, w, h, 0, 0, 256, 256, 0x8066CCFF, vaGetEffectTex_Metropolis(48));
    }
    {
        x = D_001DAFA4 * D_00240480 * 16.0f;
        y = D_001DAFA8 * D_00240484 * 16.0f;
        w = D_001DAFAC * D_00240480 * 16.0f;
        angle = (D_00248048 % 120) * -6.2831855f / 120.0f;
        hudTextureDrawFrameQuadRotated_Metropolis(x, y, w, w, angle, 128, 128, vaGetEffectTex_Metropolis(49));
    }
}
