// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern float D_00249E80[];
extern void vaSoundMobyPlayFunc_Metropolis(int, int, float *);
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
extern void vaPartType79SpawnDampedVelocity_Metropolis(float *, float *, int);
extern void attachedMobySpawnJointTrailVisualOClass1c0d_Metropolis(float *, int, int, int, int, float, float);
extern void func_003BCE08(float *, float *, float *);
extern void attachedMoby10aeChildListRemove_Metropolis(float *);
extern void vaMobyDeleteFunc_Metropolis(float *);

void attachedMobyDeleteOClass10aeChildWithBurst_Metropolis(float *child)
{
    /* The second burst exchanges the position and velocity buffers. */
    float v0[4] __attribute__((aligned(16)));
    float v1[4] __attribute__((aligned(16)));
    int i;
    float speed, angle, azimuth;

    vaSoundMobyPlayFunc_Metropolis(1, 0, child);

    for (i = 0; i < 15; i++) {
        speed = randomFloatRange_Metropolis(0, 0.37f);
        angle = randomAngleRadians_Metropolis();
        vecFromSphericalAngles_Metropolis(v1, speed, angle, randomAngleRadians_Metropolis());
        v1[2] += randomFloatRange_Metropolis(0.35f, 0.6f);
        storeLoadedSumXYZ(v1, v1, child + 4);
        speed = randomFloatRange_Metropolis(0.00250000018f, 0.0200000014f);
        angle = randomAngleRadians_Metropolis();
        vecFromSphericalAngles_Metropolis(v0, speed, angle, randomAngleRadians_Metropolis());
        vaPartType16Spawn_Metropolis(v1, v0, 0x4f7f7f7f, 0x202020, randomIntRangeInclusive_Metropolis(30, 57), 150000.0f);
    }

    for (i = 0; i < 20; i++) {
        register float raw __asm__("$f21");
        azimuth = vaFastArcTan_Metropolis(D_00249E80[80] - child[4], D_00249E80[81] - child[5]);
        /* Advance the RNG even though the first sample is discarded. */
        (void)randomSignedFloatRange_Metropolis(1, 2);
        v0[0] = child[4] + randomSignedFloatRange_Metropolis(0, 0.15f);
        v0[1] = child[5] + randomSignedFloatRange_Metropolis(0, 0.15f);
        v0[2] = child[6] + randomSignedFloatRange_Metropolis(0, 0.15f);
        raw = randomFloatRange_Metropolis(3, 7);
        angle = angleAddWrapPi_Metropolis(azimuth, randomSignedFloatRange_Metropolis(0, 2.61799383f));
        speed = raw * (1.0f / 60.0f);
        v1[0] = vaFastCosf_Metropolis(angle) * speed;
        v1[1] = vaFastSinf_Metropolis(angle) * speed;
        v1[2] = 0;
        v1[2] = randomFloatRange_Metropolis(5, 10) * (1.0f / 60.0f);
        vaPartType79SpawnDampedVelocity_Metropolis(v0, v1, 170);
    }
    attachedMobySpawnJointTrailVisualOClass1c0d_Metropolis(child, 78, 79, 10, 1, 1.5f, 1.2f);

    for (i = 0; i < 10; i++) {
        float launchSpeed;
        speed = randomFloatRange_Metropolis(0, 0.35f);
        angle = randomAngleRadians_Metropolis();
        vecFromSphericalAngles_Metropolis(v1, speed, angle, randomAngleRadians_Metropolis());
        v1[2] += 0.25f;
        storeLoadedSumXYZ(v1, v1, child + 4);
        launchSpeed = randomFloatRange_Metropolis(0.05000000447f, 0.10000000894f);
        vecFromSphericalAngles_Metropolis(v0, launchSpeed, randomAngleRadians_Metropolis(), 1.22173047f);
        v0[2] = randomFloatRange_Metropolis(3, 5) * (1.0f / 60.0f);
        func_003BCE08(child, v1, v0);
    }
    attachedMoby10aeChildListRemove_Metropolis(child);
    vaMobyDeleteFunc_Metropolis(child);
}
