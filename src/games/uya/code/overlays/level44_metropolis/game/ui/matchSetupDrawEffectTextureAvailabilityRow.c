// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DAF58 D_001DAF5C D_001DAF60 D_001DAF64 D_001DAF68 D_001DAF6C D_001DAF70

#include "metropolis_match_setup.h"

extern int D_00240480, D_00240484;
extern float D_001DAF58, D_001DAF5C, D_001DAF60, D_001DAF64, D_001DAF68, D_001DAF6C;
extern int D_001DAF70;
extern long vaGetEffectTex_Metropolis(int index);
extern void vaDrawSprite_Metropolis(float x, float y, float width, float height, int u, int v, int tw, int th, long color, long texture);

void matchSetupDrawEffectTextureAvailabilityRow_Metropolis(void)
{
    if (D_0034F680.weapons[0])
        vaDrawSprite_Metropolis(D_001DAF68 * D_00240480, D_001DAF60 * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x8066CCFF, vaGetEffectTex_Metropolis(36));
    else
        vaDrawSprite_Metropolis(D_001DAF68 * D_00240480, D_001DAF60 * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x80808080, vaGetEffectTex_Metropolis(36));

    if (D_0034F680.weapons[1])
        vaDrawSprite_Metropolis(D_001DAF68 * D_00240480, (D_001DAF60 + D_001DAF64) * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x8066CCFF, vaGetEffectTex_Metropolis(37));
    else
        vaDrawSprite_Metropolis(D_001DAF68 * D_00240480, (D_001DAF60 + D_001DAF64) * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x80808080, vaGetEffectTex_Metropolis(37));

    if (D_0034F680.weapons[2])
        vaDrawSprite_Metropolis(D_001DAF68 * D_00240480, (D_001DAF60 + D_001DAF64 * 2.0f) * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x8066CCFF, vaGetEffectTex_Metropolis(38));
    else
        vaDrawSprite_Metropolis(D_001DAF68 * D_00240480, (D_001DAF60 + D_001DAF64 * 2.0f) * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x80808080, vaGetEffectTex_Metropolis(38));

    if (D_0034F680.weapons[3])
        vaDrawSprite_Metropolis(D_001DAF68 * D_00240480, (D_001DAF60 + D_001DAF64 * 3.0f) * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x8066CCFF, vaGetEffectTex_Metropolis(39));
    else
        vaDrawSprite_Metropolis(D_001DAF68 * D_00240480, (D_001DAF60 + D_001DAF64 * 3.0f) * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x80808080, vaGetEffectTex_Metropolis(39));

    if (D_0034F680.weapons[4])
        vaDrawSprite_Metropolis(D_001DAF6C * D_00240480, D_001DAF60 * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x8066CCFF, vaGetEffectTex_Metropolis(40));
    else
        vaDrawSprite_Metropolis(D_001DAF6C * D_00240480, D_001DAF60 * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x80808080, vaGetEffectTex_Metropolis(40));

    if (D_0034F680.weapons[5])
        vaDrawSprite_Metropolis(D_001DAF6C * D_00240480, (D_001DAF60 + D_001DAF64) * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x8066CCFF, vaGetEffectTex_Metropolis(41));
    else
        vaDrawSprite_Metropolis(D_001DAF6C * D_00240480, (D_001DAF60 + D_001DAF64) * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x80808080, vaGetEffectTex_Metropolis(41));

    if (D_0034F680.weapons[6])
        vaDrawSprite_Metropolis(D_001DAF6C * D_00240480, (D_001DAF60 + D_001DAF64 * 2.0f) * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x8066CCFF, vaGetEffectTex_Metropolis(42));
    else
        vaDrawSprite_Metropolis(D_001DAF6C * D_00240480, (D_001DAF60 + D_001DAF64 * 2.0f) * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x80808080, vaGetEffectTex_Metropolis(42));

    if (D_0034F680.weapons[7])
        vaDrawSprite_Metropolis(D_001DAF6C * D_00240480, (D_001DAF60 + D_001DAF64 * 3.0f) * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x8066CCFF, vaGetEffectTex_Metropolis(43));
    else
        vaDrawSprite_Metropolis(D_001DAF6C * D_00240480, (D_001DAF60 + D_001DAF64 * 3.0f) * D_00240484,
           D_001DAF58 * D_00240480, D_001DAF5C * D_00240484,
           0, 0, D_001DAF70, D_001DAF70, 0x80808080, vaGetEffectTex_Metropolis(43));
}
