// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D7DE0 D_001D7DE4 D_001D7DE8 D_001D7DEC

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vaDeletePart_Metropolis(void *part);
extern float D_001D7DE0;
extern int D_001D7DE4;
extern float D_001D7DE8;
extern unsigned char D_001D7DEC;
extern float D_00249FC0[4];
extern unsigned char *D_00293074[];

typedef struct {
    int unused;
    unsigned char *owner;
    int frame;
} AttachedParticle;

void func_0048FCD8(unsigned char *part)
{
    float diff[4] __attribute__((aligned(16)));
    AttachedParticle *state = (AttachedParticle *)((unsigned)part + 32);

    int color = D_001D7DE4;
    float scale = D_001D7DE0;

    *(int *)(part + 4) = color;
    *(float *)(part + 12) = scale;
    part[8] += D_001D7DEC;

    {
        UyaQuadword reference, delta;

        /* The low relocation addresses the first lane of an aligned vector load. */
        __asm__ ("lqc2 %0,%1" : "=j"(reference) : "m"(D_00249FC0[0]));
        delta = loadVector((float *)(state->owner + 16));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(reference));
        storeVector(diff, delta);
    }
    vecNormalizeToLength_Metropolis(diff, diff, D_001D7DE8);
    storeLoadedSumXYZ((float *)(part + 16), (float *)(state->owner + 16), diff);

    part[2] = D_00293074[0][state->frame / 2];
    if (++state->frame >= 31)
        state->frame = 0;
    if (!*(short *)(part + 10))
        vaDeletePart_Metropolis(part);
}
