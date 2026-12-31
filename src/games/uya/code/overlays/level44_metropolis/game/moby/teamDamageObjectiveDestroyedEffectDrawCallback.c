// shelf-compile-profile: g32_opt_stack_vu0_ps2eeas_g32
// shelf-hoist-only: D_001DC350 D_001DC370 D_001DC374 D_001DC378 D_001DC37C D_001DC380

#include "metropolis_vector.h"

extern int D_001DC350, D_001DC370, D_001DC374, D_001DC378, D_001DC37C, D_001DC380;
extern int D_00247BE0[8];
extern float vaFastSinf_Metropolis(float);
extern void vecLerp3_Metropolis(float *, float *, float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern int vaColorLerpFunc_Metropolis(int, int, float);
extern float randomAngleRadians_Metropolis(void);
extern void vaDrawBillboardQuad_Metropolis(float *, int, int, int, float, float, float);
extern void mobyGetJointWorldPosition_Metropolis(void *, int, float *);
extern void func_004508E8(float *, float *, int, int, float, float, float, int, int, int, int);

void teamDamageObjectiveDestroyedEffectDrawCallback_Metropolis(unsigned char *moby)
{
    float a[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    float joint[4] __attribute__((aligned(16)));
    float *data = *(float **)(moby + 104);
    float blend = vaFastSinf_Metropolis(data[19] * 3.14159265f);
    int color;

    addLoadedOffset(a, data, data + 4);
    vecLerp3_Metropolis(a, data, a, blend);
    addLoadedOffset(b, data + 8, data + 12);
    vecLerp3_Metropolis(b, data + 8, b, blend);
    vecLerp3_Metropolis(pos, a, b, data[19]);

    /* The GP slot D_001DC350 addresses the first word of D_00247BE0. */
    color = vaColorLerpFunc_Metropolis(D_001DC350, D_00247BE0[1], randomFloatRange_Metropolis(0, 1));
    vaDrawBillboardQuad_Metropolis(pos, 49, color, 1, 1.0f, 0, randomAngleRadians_Metropolis());
    color = vaColorLerpFunc_Metropolis(D_00247BE0[2], D_00247BE0[3], randomFloatRange_Metropolis(0, 1));
    vaDrawBillboardQuad_Metropolis(pos, 49, color, 1, 0.6f, 0, randomAngleRadians_Metropolis());
    color = vaColorLerpFunc_Metropolis(D_00247BE0[4], D_00247BE0[5], randomFloatRange_Metropolis(0, 1));
    vaDrawBillboardQuad_Metropolis(pos, 11, color, 1, 1.4f, 0, randomAngleRadians_Metropolis());
    color = vaColorLerpFunc_Metropolis(D_00247BE0[6], D_00247BE0[7], randomFloatRange_Metropolis(0, 1));
    vaDrawBillboardQuad_Metropolis(pos, 11, color, 1, 0.9f, 0, randomAngleRadians_Metropolis());

    mobyGetJointWorldPosition_Metropolis(*(void **)(data + 16), 0, joint);
    func_004508E8(joint, pos, D_001DC380, 1, 0.05f, 0.5f, 0, D_001DC370, D_001DC374, D_001DC378, D_001DC37C);
}
