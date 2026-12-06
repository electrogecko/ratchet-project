/* shelf-compile-profile: opt_stack_nosplit */
extern void effectMultiTargetLinkBuildSegmentPoints_Metropolis(void *buf, int count, void *a0, float f);
extern float randomFloatRange_Metropolis(float a, float b);
extern int vaColorLerpFunc_Metropolis(int a0, int a1, float f);
extern void effectMultiTargetLinkDrawSegmentStrip_Metropolis(void *buf, int count, int *c0, int *c1, void *tex, float f12, float f13, float f14);

void effectMultiTargetLinkDrawSlot_Metropolis(unsigned char *a0, unsigned char *a1) {
    int count = *(int *)(a1 + 0);
    unsigned char buf[count * 16];
    int c0[4];
    int c1[4];
    float f20, f22, f21;
    effectMultiTargetLinkBuildSegmentPoints_Metropolis(buf, count, a0, *(float *)(a1 + 24));
    f20 = randomFloatRange_Metropolis(*(float *)(a1 + 44), *(float *)(a1 + 48));
    f22 = randomFloatRange_Metropolis(*(float *)(a1 + 28), *(float *)(a1 + 32));
    f21 = randomFloatRange_Metropolis(*(float *)(a1 + 36), *(float *)(a1 + 40));
    c0[0] = vaColorLerpFunc_Metropolis(0, *(int *)(a0 + 32), f20);
    c0[1] = vaColorLerpFunc_Metropolis(0, *(int *)(a0 + 36), f20);
    c1[0] = vaColorLerpFunc_Metropolis(0, *(int *)(a0 + 40), f20);
    c1[1] = vaColorLerpFunc_Metropolis(0, *(int *)(a0 + 44), f20);
    effectMultiTargetLinkDrawSegmentStrip_Metropolis(buf, *(int *)(a1 + 0), c0, c1, a1 + 52, f22, f21, *(float *)(a1 + 4));
}
