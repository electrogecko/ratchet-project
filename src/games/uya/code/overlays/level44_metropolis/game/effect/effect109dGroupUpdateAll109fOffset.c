// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void effect109dGroupSortCandidatesByDistance_Metropolis(float *, float *, void *, int);

void effect109dGroupUpdateAll109fOffset_Metropolis(unsigned char *moby)
{
    unsigned char *state = *(unsigned char **)(moby + 104);
    int count = *(int *)state;
    float temp[2][4] __attribute__((aligned(16)));
    int i;

    if (count < 2)
        return;
    for (i = 0; i < count; i++) {
        unsigned char *child = ((unsigned char **)(state + 16))[i];
        if (*(short *)(child + 0xaa) != 0x109f)
            return;
    }
    if (!*(int *)(state + 120))
        return;

    /* Normalize the horizontal direction for the two-candidate sort. */
    storeLoadedDifferenceXYZ(temp[1], (float *)(state + 144), (float *)(state + 160));
    *(UyaQuadword *)temp[0] = *(UyaQuadword *)temp[1];
    temp[0][2] = 0;
    vecNormalizeToLength_Metropolis(temp[0], temp[0], 1.0f);
    effect109dGroupSortCandidatesByDistance_Metropolis(temp[0], (float *)(state + 160), state + 16, 2);
}
