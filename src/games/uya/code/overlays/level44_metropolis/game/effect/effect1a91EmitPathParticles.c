// shelf-compile-profile: g64_opt_stack_vu0_ps2eeas_g64
// shelf-hoist-only: D_001DBFE4 D_001DBF8C D_001DBFD8 D_001DBFDC D_001DBFE0 D_001DBFA8

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
extern int D_001DBFE4, D_001DBF8C;
extern float D_001DBFD8, D_001DBFDC, D_001DBFE0;
extern Vector D_001DBFA8[3];
extern float randomFloatRange_Metropolis(float, float);
extern void mobyGetJointWorldPosition_Metropolis(unsigned char *, int, float *);
extern void effect1a91RandomHorizontalVector_Metropolis(float *, float, float);
extern int randomIntMod_Metropolis(int);
extern void *vaPartType4aSpawnScaleFromSource_Metropolis(unsigned char *, float *, float *, float *, int);

void effect1a91EmitPathParticles_Metropolis(unsigned char *moby)
{
    Vector pos, delta, velocity, temp;
    int i;

    if (!moby[49])
        return;

    for (i = 0; i < D_001DBFE4; ++i) {
        *(UyaQuadword *)temp = 0;
        temp[2] = -(randomFloatRange_Metropolis(1.5f, 2.5f) * 0.016666667f);
        *(UyaQuadword *)velocity = *(UyaQuadword *)temp;
        mobyGetJointWorldPosition_Metropolis(moby, D_001DBF8C, pos);
        pos[2] -= D_001DBFD8;
        effect1a91RandomHorizontalVector_Metropolis(delta, D_001DBFDC, D_001DBFDC + D_001DBFE0);
        storeLoadedSumXYZ(pos, pos, delta);
        vaPartType4aSpawnScaleFromSource_Metropolis(moby, pos, velocity, D_001DBFA8[randomIntMod_Metropolis(3)], 1);
    }
}
