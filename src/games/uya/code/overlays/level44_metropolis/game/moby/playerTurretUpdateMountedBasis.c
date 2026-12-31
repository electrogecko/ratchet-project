// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g0

#include "metropolis_vector.h"

typedef unsigned char u8;
extern float D_00246BC0[4];
extern void matrixFromEuler3x3_Metropolis(u8 *, u8 *);
extern void vecTransformByMatrix3_Metropolis(float *, float *, u8 *);
extern void playerBuildMovementSpaceVector_Metropolis(u8 *, u8 *, int, float, float, float);

static inline u8 *turretLink(u8 *state)
{
    return *(u8 **)(state + 504);
}

static inline u8 *pilot(u8 *state)
{
    return *(u8 **)(turretLink(state) + 728);
}

static inline u8 *pilotBody(u8 *state)
{
    return *(u8 **)(pilot(state) + 1060);
}

void playerTurretUpdateMountedBasis_Metropolis(u8 *obj)
{
    u8 *state = *(u8 **)(obj + 104);
    UyaQuadword pos;

    if (pilot(state)) {
        matrixFromEuler3x3_Metropolis(obj + 192, obj + 240);
        vecTransformByMatrix3_Metropolis((float *)&pos, D_00246BC0, obj + 192);
        storeLoadedSumXYZ((float *)&pos, (float *)&pos, (float *)(obj + 16));

        *(UyaQuadword *)(turretLink(state) + 592) = pos;
        *(UyaQuadword *)(pilot(state) + 160) = pos;
        *(UyaQuadword *)(turretLink(state) + 608) = *(UyaQuadword *)(obj + 240);
        *(UyaQuadword *)(pilot(state) + 176) = *(UyaQuadword *)(obj + 240);
        *(UyaQuadword *)(pilotBody(state) + 16) = pos;

        matrixFromEuler3x3_Metropolis(pilotBody(state) + 192, pilot(state) + 176);
        playerBuildMovementSpaceVector_Metropolis(pilot(state), pilot(state) + 224, 1, 0.0f, 0.0f, 0.7f);
    }
}
