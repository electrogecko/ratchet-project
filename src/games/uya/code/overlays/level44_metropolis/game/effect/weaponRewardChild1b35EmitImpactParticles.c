// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern float vaFastArcTan_Metropolis(float, float);
extern float randomFloatRange_Metropolis(float, float);
extern float randomSignedFloatRange_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern void vaPartType2cSpawnFadeScaleLifetime_Metropolis(float *, float *, int, int, int, int, float, float, float, float, float);

void weaponRewardChild1b35EmitImpactParticles_Metropolis(float *pos, unsigned char *owner)
{
    float delta[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float heading;
    int i;

    storeLoadedDifferenceXYZ(delta, (float *)(owner + 9120), pos);
    heading = vaFastArcTan_Metropolis(delta[0], delta[1]);

    for (i = 14; i >= 0; i--) {
        float speed = randomFloatRange_Metropolis(.5f, 1.f);
        int spin = randomSignedFloatRange_Metropolis(1.f, 2.f);
        float yaw, pitch;
        /* The first size draw advances the RNG. Only the second is used. */
        float size = randomFloatRange_Metropolis(.05f, .2f) * 210000.f;

        pitch = randomFloatRange_Metropolis(0.f, 1.3962634f);
        yaw = angleAddWrapPi_Metropolis(heading, randomSignedFloatRange_Metropolis(0.f, 1.3962634f));
        vecFromSphericalAngles_Metropolis(velocity, speed * (1.f / 60), yaw, pitch);
        point[0] = pos[0] + randomSignedFloatRange_Metropolis(0.f, .1f);
        point[1] = pos[1] + randomSignedFloatRange_Metropolis(0.f, .1f);
        point[2] = pos[2] + randomSignedFloatRange_Metropolis(0.f, .1f);

        size = randomFloatRange_Metropolis(.05f, .2f) * 210000.f;
        vaPartType2cSpawnFadeScaleLifetime_Metropolis(
            point, velocity, 30, 127, 0x7f7f7f, spin, size, 500.f, 1.f, 0.f, 0.f);
    }
}
