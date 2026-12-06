/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef float f32;

extern f32 vaFastSinf_Metropolis(f32);
extern f32 vaFastCosf_Metropolis(f32);
extern f32 angleAddWrapPi_Metropolis(f32, f32);

void playerUpdateSineMotionVector2_Metropolis(u8 *moby, f32 *a, f32 *b, f32 amp, f32 da, f32 db) {
    *(f32 *)(moby + 0xF0) = amp * vaFastSinf_Metropolis(*a) * vaFastSinf_Metropolis(*b);
    *(f32 *)(moby + 0xF4) = amp * vaFastSinf_Metropolis(*a) * vaFastCosf_Metropolis(*b);
    *a = angleAddWrapPi_Metropolis(*a, da);
    *b = angleAddWrapPi_Metropolis(*b, db);
}
