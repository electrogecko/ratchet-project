/* shelf-compile-profile: opt_stack */
typedef float f32;

extern f32 angleSubWrapPi_Metropolis(f32 a, f32 b);
extern f32 vaFastCosf_Metropolis(f32 x);
extern f32 angleAddWrapPi_Metropolis(f32 a, f32 b);

f32 easeAngleBlend3_Metropolis(f32 a, f32 b, f32 t) {
    f32 diff = angleSubWrapPi_Metropolis(b, a);

    return angleAddWrapPi_Metropolis(a, diff * ((1.0f - vaFastCosf_Metropolis(t * 3.1415927f)) * 0.5f));
}
