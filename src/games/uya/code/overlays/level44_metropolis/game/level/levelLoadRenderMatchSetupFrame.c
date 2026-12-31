// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DDE08 D_001DDE0C D_001DDE10 D_001DDE14 D_001DAFF4 D_001DAFF8

#include "metropolis_quadword.h"

extern float D_0034F6B0[], D_00249FE0[];
extern int D_001DDE08, D_001DDE0C, D_001DDE10, D_001DDE14;
extern int D_00240480, D_00240484;
extern float D_001DAFF4;
extern int D_001DAFF8;
extern void matrixFromEuler3x3_Metropolis(float *matrix, const float *angles);
extern void renderRefreshCameraBasisVectors_Metropolis(void);
extern void vaSetupGifPaging_Metropolis(int mode);
extern void levelLoadDrawScrollingEffectTexturePair_Metropolis(int frame);
extern void vaDrawScreenOverlay_Metropolis(int r, int g, int b, int a);
extern long vaGetEffectTex_Metropolis(int id);
extern void renderDrawEffectQuad_Metropolis(int x, int y, int width, int height, int u, int v, int tw, int th, long color, long texture);
extern void matchSetupDrawGridAndTitle_Metropolis(int value);
extern void func_0053F1F0(void);
extern void func_0053EDC8(int *halfWidth, int *halfHeight);
extern void func_0053E5F0(void);
extern void matchSetupDrawEffectTextureAvailabilityRow_Metropolis(void);
extern void vaDoGifPaging_Metropolis(void);

void levelLoadRenderMatchSetupFrame_Metropolis(void)
{
    /* The two linker symbols point inside the setup and camera records. */
    matrixFromEuler3x3_Metropolis(D_00249FE0, D_0034F6B0);
    *(UyaQuadword *)((unsigned int)D_00249FE0 - 32) = *(UyaQuadword *)((unsigned int)D_0034F6B0 - 16);
    renderRefreshCameraBasisVectors_Metropolis();

    if (!D_001DDE0C) {
        D_001DDE08 = D_00240480 >> 1;
        D_001DDE0C = 1;
    }
    if (!D_001DDE14) {
        D_001DDE10 = D_00240484 >> 1;
        D_001DDE14 = 1;
    }
    vaSetupGifPaging_Metropolis(1);
    levelLoadDrawScrollingEffectTexturePair_Metropolis(*(int *)((unsigned int)D_0034F6B0 - 36) + 26);
    vaDrawScreenOverlay_Metropolis(0, 0, 0, (int)(D_001DAFF4 * 128.0f));
    renderDrawEffectQuad_Metropolis(
        0, 0, D_001DDE08, D_001DDE10, 0, D_001DAFF8, 256, 256 - D_001DAFF8,
        (long)(int)0x80808080, vaGetEffectTex_Metropolis(24));
    renderDrawEffectQuad_Metropolis(
        D_001DDE08, 0, D_001DDE08, D_001DDE10, 0, D_001DAFF8, 256, 256 - D_001DAFF8,
        (long)(int)0x80808080, vaGetEffectTex_Metropolis(25));
    renderDrawEffectQuad_Metropolis(
        0, D_001DDE10, D_001DDE08, D_001DDE10, 0, 0, 256, 256 - D_001DAFF8,
        (long)(int)0x80808080, vaGetEffectTex_Metropolis(22));
    renderDrawEffectQuad_Metropolis(
        D_001DDE08, D_001DDE10, D_001DDE08, D_001DDE10, 0, 0, 256, 256 - D_001DAFF8,
        (long)(int)0x80808080, vaGetEffectTex_Metropolis(23));
    matchSetupDrawGridAndTitle_Metropolis(10);
    func_0053F1F0();
    func_0053EDC8(&D_001DDE08, &D_001DDE10);
    func_0053E5F0();
    matchSetupDrawEffectTextureAvailabilityRow_Metropolis();
    vaDoGifPaging_Metropolis();
}
