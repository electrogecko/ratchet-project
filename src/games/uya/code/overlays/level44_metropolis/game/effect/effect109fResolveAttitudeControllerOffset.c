// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

#define POSITION ((float *)(moby + 0x10))
#define OFFSET ((float *)(state + 0xA0))

extern int mobyAttitudeResolveCollisionSphereContact_Metropolis(void *moby, void *state);
extern int mobyAttitudeConstrainToIndexedPolyline_Metropolis(void *moby, void *state);
extern float vecLength3_Metropolis(const float *v);
extern void vecNormalize3ToLength_Metropolis(float *out, const float *v, float length);
extern int vaFastDecTimeInt_Metropolis(int *timer);

void effect109fResolveAttitudeControllerOffset_Metropolis(
    unsigned char *moby, unsigned char *state, const float *origin, float *unusedScratch)
{
    float start[4] __attribute__((aligned(16)));
    int changed;
    int i;
    float distance;

    if ((*(unsigned long *)(state + 0x38) & 0x404) == 4)
        OFFSET[2] = 0.0f;
    storeLoadedSumXYZ(POSITION, POSITION, OFFSET);
    *(UyaQuadword *)start = *(UyaQuadword *)POSITION;
    *(int *)(state + 0x84) = 0;
    clearQuadword(state + 0x60);

    changed = 0;
    for (i = 0; i < 8; i++) {
        int contact = mobyAttitudeResolveCollisionSphereContact_Metropolis(moby, state);
        contact |= mobyAttitudeConstrainToIndexedPolyline_Metropolis(moby, state);
        changed |= contact;
        if (!contact)
            break;
    }

    if (changed) {
        subtractLoadedOffset(OFFSET, POSITION, origin);
        distance = vecLength3_Metropolis(OFFSET);
        if (distance > *(float *)(state + 0xB0))
            vecNormalize3ToLength_Metropolis(OFFSET, OFFSET, *(float *)(state + 0xB0));
        else
            *(float *)(state + 0xB0) = distance;
        if (POSITION[2] <= *(float *)(state + 0x90)) {
            if (POSITION[2] < origin[2])
                POSITION[2] = origin[2];
            if (OFFSET[2] < 0.0f)
                OFFSET[2] = 0.0f;
        }
        if (*(float *)(state + 0xB0) < *(float *)(state + 0x28) * 0.5f)
            ++*(int *)(state + 0x80);
        else
            vaFastDecTimeInt_Metropolis((int *)(state + 0x80));
    } else {
        vaFastDecTimeInt_Metropolis((int *)(state + 0x80));
    }
    storeLoadedDifferenceXYZ((float *)(state + 0x70), POSITION, start);
}
