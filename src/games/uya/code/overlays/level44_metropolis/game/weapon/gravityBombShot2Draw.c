/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));

struct Vec { f32 x, y, z, w; };

extern s32 mobyValidateOClassEffectHandle_Metropolis(s16 a0, s32 a1);
extern void vaMobyDeleteFunc_Metropolis(u8 *moby);

void gravityBombShot2Draw_Metropolis(u8 *moby) {
    u8 *pvar;
    if (moby != 0 && *(u8 *)(moby + 0x20) != 0xFE && *(u8 *)(moby + 0x20) != 0xFD) {
        pvar = *(u8 **)(moby + 0x68);
        if (pvar != 0) {
            if (mobyValidateOClassEffectHandle_Metropolis(*(s16 *)(moby + 0xAA), *(s32 *)(pvar + 0x28)) == 0) {
                vaMobyDeleteFunc_Metropolis(moby);
            } else {
                struct Vec v;
                *(u128 *)&v = *(u128 *)(moby + 0x10);
                v.w = 2.0f;
            }
        }
    }
}
