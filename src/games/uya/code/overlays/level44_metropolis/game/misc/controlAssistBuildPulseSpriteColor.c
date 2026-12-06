/* shelf-compile-profile: opt_stack */
typedef unsigned int u32;
typedef int s32;
typedef float f32;

extern f32 angleAddWrapPi_Metropolis(f32, f32);
extern f32 vaFastSinf_Metropolis(f32);
extern u32 vaColorLerpFunc_Metropolis(u32, u32, f32);

u32 controlAssistBuildPulseSpriteColor_Metropolis(f32 *phase, s32 *ticks, s32 override, f32 rate) {
    s32 t = *ticks + 1;
    u32 alpha;
    u32 res;
    *ticks = t;
    if (t >= 21) {
        *ticks = 20;
    }
    *phase = angleAddWrapPi_Metropolis(*phase, rate * 0.017453292f * 0.016666668f);
    alpha = (*ticks * 5) << 24;
    res = vaColorLerpFunc_Metropolis(alpha | 0xFF0F, alpha | 0xFFFFFF, vaFastSinf_Metropolis(*phase) * 0.5f + 0.5f);
    if (override != 0) {
        res = 0x600000FF;
    }
    return res;
}
