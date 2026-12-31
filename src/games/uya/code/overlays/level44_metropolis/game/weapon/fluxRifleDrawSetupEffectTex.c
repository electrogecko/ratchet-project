// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DBAD8 D_001DBADC D_001DBAE0 D_001DBAE4 D_001DBAE8 D_001DBAEC D_001DBAF0 D_001DBAF4 D_001DBAF8 D_001DBAFC D_001DBB00 D_001DBB04 D_001DBB08

typedef long GsWord;
extern int D_00240480, D_00240484;
extern int *D_002412A0;
extern struct { int pad[2], buffer; } D_001FC5D0;
extern void fluxRifleDrawSetupSingleViewEffectTex_Metropolis(void);
extern void gfxEmitOverlayFullscreenMask_Metropolis(void);
extern int D_001DBAD8, D_001DBADC, D_001DBAE0;
extern int D_001DBAE4, D_001DBAE8, D_001DBAEC, D_001DBAF0;
extern int D_001DBAF4, D_001DBAF8, D_001DBAFC, D_001DBB00;
extern int D_001DBB04, D_001DBB08;
extern void gfxEmitExtendedGifStatePacket_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(int, GsWord);
extern GsWord vaGetEffectTex_Metropolis(int);
extern void renderDrawEffectQuad_Metropolis(int, int, int, int, int, int, int, int, GsWord, GsWord);

void fluxRifleDrawSetupEffectTex_Metropolis(void)
{
    GsWord tex;
    register int *views __asm__("$2") = D_002412A0;

    if (*views == 1) {
        fluxRifleDrawSetupSingleViewEffectTex_Metropolis();
        return;
    }

    gfxEmitExtendedGifStatePacket_Metropolis();
    vaVU0_addGSRegister_Metropolis(78, ((D_001FC5D0.buffer >> 13) | 0x1000000) | (1L << 32));
    renderDrawEffectQuad_Metropolis(0, 0,
                                    (int)(D_00240480 * .5f), (int)(D_00240484 * .5f), 0, 0,
                                    127, 127, 0x2f202020, vaGetEffectTex_Metropolis(70));
    renderDrawEffectQuad_Metropolis(D_00240480, 0,
                                    -(int)(D_00240480 * .5f), (int)(D_00240484 * .5f), 0, 0,
                                    127, 127, 0x2f202020, vaGetEffectTex_Metropolis(70));
    renderDrawEffectQuad_Metropolis(0, D_00240484,
                                    (int)(D_00240480 * .5f), -(int)(D_00240484 * .5f), 0, 0,
                                    127, 127, 0x2f202020, vaGetEffectTex_Metropolis(70));
    renderDrawEffectQuad_Metropolis(D_00240480, D_00240484,
                                    -(int)(D_00240480 * .5f), -(int)(D_00240484 * .5f), 0, 0,
                                    127, 127, 0x2f202020, vaGetEffectTex_Metropolis(70));

    /* Recheck the view count after the four texture draws. */
    if (*D_002412A0 == 1) {
        vaVU0_addGSRegister_Metropolis(66, (GsWord)D_001DBAE4 | (GsWord)D_001DBAE8 << 2 |
                                         (GsWord)D_001DBAEC << 4 | (GsWord)D_001DBAF0 << 6 | (1L << 39));
        gfxEmitOverlayFullscreenMask_Metropolis();
        tex = vaGetEffectTex_Metropolis(D_001DBAD8);
        renderDrawEffectQuad_Metropolis(0, 0,
                                        (int)(D_00240480 * .5f), (int)(D_00240484 * .5f), 0, 0,
                                        255, 255, D_001DBADC, tex);
        renderDrawEffectQuad_Metropolis(D_00240480, 0,
                                        -(int)(D_00240480 * .5f), (int)(D_00240484 * .5f), 0, 0,
                                        255, 255, D_001DBADC, tex);
        renderDrawEffectQuad_Metropolis(0, D_00240484,
                                        (int)(D_00240480 * .5f), -(int)(D_00240484 * .5f), 0, 0,
                                        255, 255, D_001DBADC, tex);
        renderDrawEffectQuad_Metropolis(D_00240480, D_00240484,
                                        -(int)(D_00240480 * .5f), -(int)(D_00240484 * .5f), 0, 0,
                                        255, 255, D_001DBADC, tex);
        vaVU0_addGSRegister_Metropolis(66, (GsWord)D_001DBAE4 | (GsWord)D_001DBAE8 << 2 |
                                         (GsWord)D_001DBAEC << 4 | (GsWord)D_001DBAF0 << 6 | (1L << 39));
        vaVU0_addGSRegister_Metropolis(66, (GsWord)D_001DBAF4 | (GsWord)D_001DBAF8 << 2 |
                                         (GsWord)D_001DBAFC << 4 | (GsWord)D_001DBB00 << 6 | (1L << 39));
        renderDrawEffectQuad_Metropolis(0, 0, D_00240480, D_00240484, D_001DBB04, D_001DBB08,
                                        D_00240480 - 20, D_00240484 - 20, D_001DBAE0, vaGetEffectTex_Metropolis(-7));
    }
    vaVU0_addGSRegister_Metropolis(78, 0x1000000 | (D_001FC5D0.buffer >> 13));
}
