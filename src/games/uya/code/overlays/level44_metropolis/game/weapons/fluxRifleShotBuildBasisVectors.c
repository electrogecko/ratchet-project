/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;

extern void vecNormalizeToLength_Metropolis(void *dst, void *src, float len);
extern void vecCross_Metropolis(void *dst, void *a, void *b);

void fluxRifleShotBuildBasisVectors_Metropolis(u8 *moby, void *up) {
    vecNormalizeToLength_Metropolis(moby + 0xC0, *(void **)(moby + 0x68), 1.0f);
    vecCross_Metropolis(moby + 0xD0, moby + 0xC0, up);
    vecNormalizeToLength_Metropolis(moby + 0xD0, moby + 0xD0, 1.0f);
    vecCross_Metropolis(moby + 0xE0, moby + 0xD0, moby + 0xC0);
}
