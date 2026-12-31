// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DB230 D_001DB234

#include "metropolis_vector.h"

extern int D_00249750;
extern float D_001DB230, D_001DB234;
extern float D_00249E80[];
extern float randomFloatRange_Metropolis(float, float);
extern float randomAngleRadians_Metropolis(void);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void vaPartType16Spawn_Metropolis(float *, float *, int, int, int, float);
extern float vaFastArcTan_Metropolis(float, float);
extern float randomSignedFloatRange_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern void vaPartType63SpawnDampedVelocity_Metropolis(float *, float *, int);
extern void effectChildListRemove_Metropolis(float *);
extern void vaMobyDeleteFunc_Metropolis(float *);

void attachedMobyDeleteChildWithBurst_Metropolis(float *child)
{
    /* The second burst exchanges the position and velocity buffers. */
    float v0[4] __attribute__((aligned(16)));
    float v1[4] __attribute__((aligned(16)));
    int i;
    float speed, angle, azimuth;


    for (i = 0; i < 33 - D_00249750; i++) {
        speed = randomFloatRange_Metropolis(0, 0.37f);
        angle = randomAngleRadians_Metropolis();
        vecFromSphericalAngles_Metropolis(v1, speed, angle, randomAngleRadians_Metropolis());
        v1[2] += randomFloatRange_Metropolis(0.35f, 0.6f);
        storeLoadedSumXYZ(v1, v1, child + 4);
        speed = randomFloatRange_Metropolis(0.00166666682344f, 1.0f / 60.0f);
        angle = randomAngleRadians_Metropolis();
        vecFromSphericalAngles_Metropolis(v0, speed, angle, randomAngleRadians_Metropolis());
        vaPartType16Spawn_Metropolis(v1, v0, 0x4f20507f, 4143, randomIntRangeInclusive_Metropolis(30, 57), 150000.0f);
    }

    for (i = 0; i < 50 - D_00249750; i++) {
        register float vertical __asm__("$f2");
        register float z __asm__("$f1");
        azimuth = vaFastArcTan_Metropolis(D_00249E80[80] - child[4], D_00249E80[81] - child[5]);
        /* Advance the RNG even though the first sample is discarded. */
        (void)randomSignedFloatRange_Metropolis(1, 2);
        v0[0] = child[4] + randomSignedFloatRange_Metropolis(0, 0.15f);
        v0[1] = child[5] + randomSignedFloatRange_Metropolis(0, 0.15f);
        v0[2] = child[6] + randomSignedFloatRange_Metropolis(0, 0.15f);
        speed = D_001DB230 * (1.0f / 60.0f);
        angle = angleAddWrapPi_Metropolis(azimuth, randomSignedFloatRange_Metropolis(0, -1.57079633f));

        v1[0] = vaFastCosf_Metropolis(angle) * speed;
        v1[1] = vaFastSinf_Metropolis(angle) * speed;
        vertical = D_001DB234;
        z = vertical * (1.0f / 60.0f);
        v1[2] = z;
        vaPartType63SpawnDampedVelocity_Metropolis(v0, v1, 300);
    }
    effectChildListRemove_Metropolis(child);
    vaMobyDeleteFunc_Metropolis(child);
}
