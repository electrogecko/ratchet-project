// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC578 D_001DC570 D_001DC574

extern int D_00241520;
extern int D_001DC578, D_001DC570, D_001DC574;
extern struct {
    char pad[336];
    short w, h;
} D_00228700;

extern void gfxEmitExtendedGifStatePacket_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);
extern unsigned long vaGetEffectTex_Metropolis(int);
extern void renderDrawEffectQuad_Metropolis(int, int, int, int, int, int, int, int, unsigned long, unsigned long);

void func_00431A90(void)
{
    unsigned long color;
    unsigned long texture;
    unsigned long second;

    gfxEmitExtendedGifStatePacket_Metropolis();
    if (D_00241520) {
        D_001DC578 = -1;
        D_001DC570 = 236;
        D_001DC574 = 240;
    }

    vaVU0_addGSRegister_Metropolis(71, 0x513f1);
    vaVU0_addGSRegister_Metropolis(66, 0x800000006aUL);
    color = 0x647f7f7f;
    texture = vaGetEffectTex_Metropolis(66);

    renderDrawEffectQuad_Metropolis(0, 0, (int)(D_00228700.w * .5f), (int)(D_00228700.h * .5f),
                                    0, 0, 255, 255, color, texture);
    renderDrawEffectQuad_Metropolis(D_00228700.w, 0, -(int)(D_00228700.w * .5f), (int)(D_00228700.h * .5f),
                                    0, 0, 255, 255, color, texture);
    renderDrawEffectQuad_Metropolis(0, D_00228700.h, (int)(D_00228700.w * .5f), -(int)(D_00228700.h * .5f),
                                    0, 0, 255, 255, color, texture);
    renderDrawEffectQuad_Metropolis(D_00228700.w, D_00228700.h, -(int)(D_00228700.w * .5f), -(int)(D_00228700.h * .5f),
                                    0, 0, 255, 255, color, texture);

    vaVU0_addGSRegister_Metropolis(66, 0x800000006aUL);
    vaVU0_addGSRegister_Metropolis(66, 0x8000000054UL);
    second = vaGetEffectTex_Metropolis(D_001DC578);
    renderDrawEffectQuad_Metropolis(0, 0, D_00228700.w, D_00228700.h, 10, 8,
                                    D_001DC570, D_001DC574, 0x7f6f6f6f, second);
}
