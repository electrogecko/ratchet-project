/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef float f32;

extern f32 randomAngleRadians_Metropolis(void);
extern f32 randomFloatRange_Metropolis(f32, f32);
extern void vecFromSphericalAngles_Metropolis(u8 *, f32, f32, f32);

void randomScatterVectorWide_Metropolis(u8 *out, f32 f12, f32 f13) {
    f32 a1 = randomAngleRadians_Metropolis();
    f32 a2 = randomAngleRadians_Metropolis();
    f32 r = randomFloatRange_Metropolis(f12, f13);
    vecFromSphericalAngles_Metropolis(out, r, a1, a2);
}
