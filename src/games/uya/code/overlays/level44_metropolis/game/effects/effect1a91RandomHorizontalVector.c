/* shelf-compile-profile: opt_stack */
typedef float f32;
f32 randomFloatRange_Metropolis(void);
f32 randomAngleRadians_Metropolis(void);
f32 vaFastCosf_Metropolis(f32);
f32 vaFastSinf_Metropolis(f32);
void effect1a91RandomHorizontalVector_Metropolis(f32* a0) {
    f32 r = randomFloatRange_Metropolis();
    f32 a = randomAngleRadians_Metropolis();
    f32 b = randomAngleRadians_Metropolis();
    f32 c = vaFastCosf_Metropolis(a);
    f32 s1 = vaFastSinf_Metropolis(b);
    a0[0] = (c * s1) * r;
    a0[1] = (vaFastSinf_Metropolis(a) * vaFastSinf_Metropolis(b)) * r;
    a0[2] = 0.0f;
}
