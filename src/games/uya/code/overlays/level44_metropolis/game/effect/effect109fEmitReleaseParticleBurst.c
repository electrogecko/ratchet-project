// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, int, float);
extern int randomIntMod_Metropolis(int);
extern float randomFloatRange_Metropolis(float, float);
extern float randomAngleRadians_Metropolis(void);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern void vecScale_Metropolis(float *, const float *, float);
extern unsigned char *vaPartType3cSpawnCollisionColorFade_Metropolis(const float *, const float *, unsigned, int, unsigned char, int, int, unsigned char *, float);

void effect109fEmitReleaseParticleBurst_Metropolis(float *origin)
{
    Vector probe, pos, velocity, drift;
    int i;

    *(UyaQuadword *)probe = *(UyaQuadword *)origin;
    probe[3] = 1.5f;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(probe, 0, 48.0f) == -1)
        return;

    for (i = 0; i < 60; ++i) {
        int flip = randomIntMod_Metropolis(2);
        float radius = randomFloatRange_Metropolis(0.0f, 0.4f);
        float angle = randomAngleRadians_Metropolis();
        float lift;

        pos[0] = vaFastCosf_Metropolis(angle) * radius;
        pos[1] = vaFastSinf_Metropolis(angle) * radius;
        pos[2] = 0.0f;
        pos[2] += randomFloatRange_Metropolis(0.3f, -0.3f);
        {
            UyaQuadword point = loadVector(pos);
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(loadVector(origin)));
            __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)pos) : "j"(point) : "memory");
        }

        *(UyaQuadword *)drift = 0;
        drift[2] = randomFloatRange_Metropolis(0.5f, 1.5f) * 0.0166666675f;
        lift = ((0.4f - radius) * 0.0500000045f) / 0.4f;
        *(UyaQuadword *)velocity = *(UyaQuadword *)drift;
        velocity[2] += lift;
        if (flip) {
            pos[2] += 2.0f;
            vecScale_Metropolis(velocity, velocity, -1.0f);
        }

        vaPartType3cSpawnCollisionColorFade_Metropolis(pos, velocity, 0x8020c040, 60,
            randomIntMod_Metropolis(255), 0, 64, 0, 1.0f);
    }
}
