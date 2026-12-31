// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
extern UyaQuadword D_25BA20;
extern void cameraCopyPlayerAnchor_Metropolis(void *, float *);
extern void vecScale_Metropolis(float *, float *, float);
extern int vaCollLineFix_Metropolis(float *, float *, int, void *, int);

int cameraResolveAdjustedAnchor_Metropolis(u8 *camera, float *out, int adjust)
{
    float anchor[4] __attribute__((aligned(16)));
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    u8 *state = camera + 336;
    float distance;

    if (!*(short *)(state + 288)) {
        cameraCopyPlayerAnchor_Metropolis(*(void **)(camera + 80), out);
        return 1;
    }

    cameraCopyPlayerAnchor_Metropolis(*(void **)(camera + 80), anchor);
    distance = *(float *)(state + 276);
    if (distance >= 30.0f || !adjust) {
        vecScale_Metropolis(offset, (float *)(camera + 144), 0.2f);
        storeLoadedSumXYZ(start, anchor, offset);
        vecScale_Metropolis(offset, (float *)(camera + 144), -30.0f);
        storeLoadedSumXYZ(end, anchor, offset);
        if (vaCollLineFix_Metropolis(start, end, 18, *(void **)(state + 240), 0)) {
            *(UyaQuadword *)out = D_25BA20;
            return 0;
        }
        *(UyaQuadword *)out = *(UyaQuadword *)anchor;
        return -1;
    }

    vecScale_Metropolis(start, (float *)(camera + 144), -distance);
    {
        /* Finish the vector store before setting the success result. */
        UyaQuadword result = loadVector(anchor);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(loadVector(start)));
        __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(result));
    }
    return 1;
}
