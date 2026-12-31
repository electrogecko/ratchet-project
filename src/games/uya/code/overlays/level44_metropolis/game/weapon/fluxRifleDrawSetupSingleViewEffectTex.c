// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D4BF0 D_001DBAD8 D_001DBADC D_001DBAE0 D_001DBAE4 D_001DBAE8 D_001DBAEC D_001DBAF0 D_001DBAF4 D_001DBAF8 D_001DBAFC D_001DBB00 D_001DBB04 D_001DBB08 D_001DBB0C D_001DBB10 D_001DBB34 D_001DBB38 D_001DBB3C

typedef long GsWord;
extern int D_00241520, D_00240484;
extern int D_001D4BF0;
extern int D_001DBAD8, D_001DBADC, D_001DBAE0;
extern int D_001DBAE4, D_001DBAE8, D_001DBAEC, D_001DBAF0;
extern int D_001DBAF4, D_001DBAF8, D_001DBAFC, D_001DBB00;
extern int D_001DBB04, D_001DBB08, D_001DBB0C, D_001DBB10;
extern int D_001DBB34, D_001DBB38, D_001DBB3C;
extern void gfxEmitExtendedGifStatePacket_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(int, GsWord);
extern GsWord vaGetEffectTex_Metropolis(int);
extern void renderDrawEffectQuad_Metropolis(int, int, int, int, int, int, int, int, GsWord, GsWord);

void fluxRifleDrawSetupSingleViewEffectTex_Metropolis(void)
{
    int width, height, w, h;
    GsWord tex, first;

    gfxEmitExtendedGifStatePacket_Metropolis();
    height = D_00240484;
    width = D_001D4BF0;
    if (D_00241520) {
        D_001DBB3C = -1;
        D_001DBB0C = 236;
        D_001DBB10 = 240;
        width = D_001DBB34;
        height = D_001DBB38;
    }

    vaVU0_addGSRegister_Metropolis(71, 0x513f1);

    /* Mirror each texture across both screen axes. */
    first = vaGetEffectTex_Metropolis(70);
    w = (int)(width * .5f);
    h = (int)(height * .5f);
    renderDrawEffectQuad_Metropolis(0, 0, w, h, 0, 0, 127, 127, 0x50101010, first);
    renderDrawEffectQuad_Metropolis(width, 0, -w, h, 0, 0, 127, 127,
                                    0x50101010, vaGetEffectTex_Metropolis(70));
    renderDrawEffectQuad_Metropolis(0, height, w, -h, 0, 0, 127, 127,
                                    0x50101010, vaGetEffectTex_Metropolis(70));
    renderDrawEffectQuad_Metropolis(width, height, -w, -h, 0, 0, 127, 127,
                                    0x50101010, vaGetEffectTex_Metropolis(70));

    vaVU0_addGSRegister_Metropolis(66, (GsWord)D_001DBAE4 | (GsWord)D_001DBAE8 << 2 |
                                     (GsWord)D_001DBAEC << 4 | (GsWord)D_001DBAF0 << 6 | (1L << 39));
    tex = vaGetEffectTex_Metropolis(D_001DBAD8);
    renderDrawEffectQuad_Metropolis(0, 0, w, h, 0, 0, 255, 255, D_001DBADC, tex);
    renderDrawEffectQuad_Metropolis(width, 0, -w, h, 0, 0, 255, 255, D_001DBADC, tex);
    renderDrawEffectQuad_Metropolis(0, height, w, -h, 0, 0, 255, 255, D_001DBADC, tex);
    renderDrawEffectQuad_Metropolis(width, height, -w, -h, 0, 0, 255, 255, D_001DBADC, tex);

    vaVU0_addGSRegister_Metropolis(66, (GsWord)D_001DBAF4 | (GsWord)D_001DBAF8 << 2 |
                                     (GsWord)D_001DBAFC << 4 | (GsWord)D_001DBB00 << 6 | (1L << 39));
    renderDrawEffectQuad_Metropolis(0, 0, width, height, D_001DBB04, D_001DBB08,
                                    D_001DBB0C, D_001DBB10, D_001DBAE0,
                                    vaGetEffectTex_Metropolis(D_001DBB3C));
}
