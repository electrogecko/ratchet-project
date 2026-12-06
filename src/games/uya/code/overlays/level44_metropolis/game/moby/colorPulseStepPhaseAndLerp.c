/* shelf-compile-profile: opt_stack */
typedef unsigned int u32;
typedef float f32;

extern f32 vaFastSinf_Metropolis(f32 x);
extern f32 angleAddWrapPi_Metropolis(f32 a, f32 b);
extern u32 vaColorLerpFunc_Metropolis(u32 a, u32 b, f32 t);

u32 colorPulseStepPhaseAndLerp_Metropolis(f32 *phase, u32 c0, u32 c1, f32 step) {
    f32 t = vaFastSinf_Metropolis(*phase) * 0.5f + 0.5f;

    *phase = angleAddWrapPi_Metropolis(*phase, step);
    return vaColorLerpFunc_Metropolis(c0, c1, t);
}
