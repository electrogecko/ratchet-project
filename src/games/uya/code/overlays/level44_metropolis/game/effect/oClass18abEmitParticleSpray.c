// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

extern float randomFloatRange_Metropolis(float, float);
extern int randomIntMod_Metropolis(int);
extern float randomAngleRadians_Metropolis(void);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern float randomSignedFloatRange_Metropolis(float, float);
/* Local EE call order places the three scale arguments before the final integer. */
extern void *spawnSprayParticle(float *, int, int, int, int, float *, float, float, float, int)
    __asm__("vaPartType35SpawnTwoPhaseScaleFade_Metropolis");

void oClass18abEmitParticleSpray_Metropolis(float *pos, int count)
{
    float velocity[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    int i;

    for (i = 0; i < count; ++i) {
        float size = randomFloatRange_Metropolis(0.1f, 2.0f);
        int spin = randomIntMod_Metropolis(2);
        float yaw, pitch, speed;

        if (!spin)
            --spin;
        yaw = randomAngleRadians_Metropolis();
        pitch = randomFloatRange_Metropolis(0.34906584f, 1.53588974f);
        speed = randomFloatRange_Metropolis(0.05f, 0.1f);
        vecFromSphericalAngles_Metropolis(velocity, speed, yaw, pitch);

        /* Retail saves the original point before applying cumulative jitter. */
        *(UyaQuadword *)origin = *(UyaQuadword *)pos;
        pos[0] += randomSignedFloatRange_Metropolis(0.0f, 0.15f);
        pos[1] += randomSignedFloatRange_Metropolis(0.0f, 0.15f);
        pos[2] += randomSignedFloatRange_Metropolis(0.0f, 0.15f);

        spawnSprayParticle(pos, 30, 0x7f207f7f, 0, spin, velocity,
            size * 0.1f, size, 0.00300000003f, 0);
        spawnSprayParticle(pos, 30, 0x7f7f7f7f, 1, -spin, velocity,
            size * 0.07f, size * 0.7f, 0.00300000003f, 0);
    }
}
