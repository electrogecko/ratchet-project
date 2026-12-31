// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

extern float randomFloatRange_Metropolis(float, float);
extern int randomIntMod_Metropolis(int);
extern float randomAngleRadians_Metropolis(void);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern float randomSignedFloatRange_Metropolis(float, float);
/* EE integer and float arguments occupy separate register banks. */
extern unsigned char *spawnShieldSpark(float *, int, float, float, int, int, int, float *, float, int)
    __asm__("vaPartType35SpawnTwoPhaseScaleFade_Metropolis");

static inline void finishSpark(unsigned char *part)
{
    if (part)
        part[9] = 116;
    /* Keep the mode write and the allocation that follows in separate scheduling regions. */
    __asm__ volatile ("" : : : "memory");
}

void shieldEffectEmitSourceSparkParticles_Metropolis(float *origin, int color)
{
    float velocity[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    int i;

    for (i = 0; i < 8; ++i) {
        float size = randomFloatRange_Metropolis(1.0f, 6.0f);
        int spin = randomIntMod_Metropolis(2);
        float speed, yaw, pitch;
        unsigned char *part;

        if (!spin)
            --spin;
        speed = randomFloatRange_Metropolis(0.5f, 6.0f) * 0.0166666675f;
        yaw = randomAngleRadians_Metropolis();
        pitch = randomAngleRadians_Metropolis();
        vecFromSphericalAngles_Metropolis(velocity, speed, yaw, pitch);

        *(UyaQuadword *)pos = *(UyaQuadword *)origin;
        pos[0] += randomSignedFloatRange_Metropolis(0.0f, 0.1f);
        pos[1] += randomSignedFloatRange_Metropolis(0.0f, 0.1f);
        pos[2] += randomSignedFloatRange_Metropolis(0.0f, 0.1f);

        part = spawnShieldSpark(pos, 20, size * 0.1f, size, color | 0x7f000000, 0, spin, velocity, 0.0f, 1);
        finishSpark(part);
        part = spawnShieldSpark(pos, 20, size * 0.04f, size * 0.4f, 0x7f7f7f7f, 1, -spin, velocity, 0.0f, 1);
        finishSpark(part);
    }
}
