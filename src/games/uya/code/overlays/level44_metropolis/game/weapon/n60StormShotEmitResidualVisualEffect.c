// shelf-compile-profile: g8_opt_stack_nosplit_ps2eeas

#include "metropolis_quadword.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern UyaQuadword D_00242AB0;
extern int vaCollMobysSphereFix_Metropolis(void *, int, void *, void *, float);

typedef struct {
    float velocity[4];
    unsigned char *owner;
    unsigned mask;
    unsigned char mode;
    unsigned char flags;
    unsigned short objectId;
    float strength;
    unsigned secondaryMask;
} EmitParams;

void n60StormShotEmitResidualVisualEffect_Metropolis(unsigned char *shot, float strength)
{
    unsigned char *state = *(unsigned char **)(shot + 104);
    EmitParams params __attribute__((aligned(16)));

    params.owner = shot;
    params.mask = *(unsigned *)(state + 100);
    params.strength = strength;
    params.secondaryMask = 1;
    *(UyaQuadword *)params.velocity = D_00242AB0;
    vecNormalizeToLength_Metropolis(params.velocity, params.velocity, 1.0f);

    params.velocity[3] = 5627.9248f;
    params.mode = 3;
    params.flags = 2;
    params.objectId = *(unsigned short *)(shot + 170);
    vaCollMobysSphereFix_Metropolis(shot + 16, 0, 0, &params, *(float *)(state + 104));
}
