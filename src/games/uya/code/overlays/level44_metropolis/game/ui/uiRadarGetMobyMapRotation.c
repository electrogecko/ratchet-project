/* shelf-compile-profile: shared */
typedef unsigned char u8;
typedef float f32;

extern f32 D_001D8198;
extern f32 angleAddWrapPi_Metropolis(f32, f32);

f32 uiRadarGetMobyMapRotation_Metropolis(u8 *moby) {
    return angleAddWrapPi_Metropolis(*(f32 *)(moby + 0xF8), D_001D8198);
}
