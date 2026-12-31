// shelf-compile-profile: g16_opt_stack_vu0_fpu1_ps2eeas_g8

#include "metropolis_vector.h"

typedef unsigned char u8;
extern u8 D_0024A040[][1120];
extern int D_00247EE8[4];
extern UyaQuadword D_0025BA30[];
extern float vecLength_Metropolis(float *);
extern void vecDivideByScalar_Metropolis(float *, float *, float);
extern int vaCollsphereFix_Metropolis(float *, int, int, float);

#define CONTEXT (*(u8 **)(slot + 80))

void cameraCommitBlendedContextVector_Metropolis(int player, float *position, float radius)
{
    u8 *slot = D_0024A040[player];
    float delta[4] __attribute__((aligned(16)));
    float start[4] __attribute__((aligned(16)));
    float *anchor = (float *)(CONTEXT + 100);
    int steps, i, tries;

    start[0] = anchor[0];
    start[1] = anchor[1];
    start[2] = anchor[2];
    start[3] = 0;
    if (*(short *)(CONTEXT + 138)) {
        *(UyaQuadword *)slot = *(UyaQuadword *)position;
        *(short *)(CONTEXT + 138) = 0;
        return;
    }

    storeLoadedDifferenceXYZ(delta, position, start);
    steps = (int)(vecLength_Metropolis(delta) / (radius * 0.9f)) + 1;
    vecDivideByScalar_Metropolis(delta, delta, (float)steps);
    *(UyaQuadword *)position = *(UyaQuadword *)start;

    for (i = 0; i < steps; i++) {
        storeLoadedSumXYZ(position, position, delta);
        for (tries = 0; tries < 6; tries++) {
            if (!vaCollsphereFix_Metropolis(position, D_00247EE8[player], *(int *)(slot + 576), radius))
                break;
            *(UyaQuadword *)position = D_0025BA30[0];
            if (!CONTEXT[137])
                CONTEXT[137] = 1;
        }
    }
    *(UyaQuadword *)slot = *(UyaQuadword *)position;
}

#undef CONTEXT
