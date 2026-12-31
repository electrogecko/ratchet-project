// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vec[4] __attribute__((aligned(16)));
extern u8 *D_00293034[];
extern float randomFloatRange_Metropolis(float, float);
extern float randomSignedFloatRange_Metropolis(float, float);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern int func_19D650(void);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern u8 *vaPartType2cSpawnFadeScaleLifetime_Metropolis(const UyaQuadword *, const float *, int, int, int, int, float, float, float, float, float);

void vehicleWeaponShot15a5EmitSpawnParticles_Metropolis(u8 *obj, float *axis)
{
    Vec velocity, position;
    u8 *state = *(u8 **)(obj + 104);
    float size = randomFloatRange_Metropolis(200.0f, 1000.0f);
    int step = (int)randomSignedFloatRange_Metropolis(1.0f, 3.0f);
    int alpha, color, duration;
    u8 *part;

    /* Reuse the random direction scratch vector for the spawn point. */
    *(UyaQuadword *)position = 0;
    position[0] = randomFloatRange_Metropolis(-1.0f, 1.0f);
    position[1] = randomFloatRange_Metropolis(-1.0f, 1.0f);
    position[2] = randomFloatRange_Metropolis(-1.0f, 1.0f);
    *(UyaQuadword *)velocity = *(UyaQuadword *)position;
    vecNormalizeToLength_Metropolis(velocity, velocity, randomFloatRange_Metropolis(0.1f, 0.2f) * (1.0f / 60.0f));
    vecNormalizeToLength_Metropolis(position, axis, -randomFloatRange_Metropolis(0.1f * (1.0f / 60.0f), 1.0f / 60.0f));
    {
        register UyaQuadword delta __asm__("vf2") = loadVector(position);
        UyaQuadword v = loadVector(velocity);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(v) : "j"(delta));
        storeVector(velocity, v);
    }
    vecNormalizeToLength_Metropolis(position, axis, randomFloatRange_Metropolis(0.0f, 1.0f) * *(float *)(state + 56));
    storeLoadedSumXYZ(position, position, (float *)(obj + 16));

    if (func_19D650() & 1) {
        alpha = 64;
        color = 0;
        size += size;
    } else {
        alpha = 127;
        color = 0x406080;
    }
    duration = randomIntRangeInclusive_Metropolis(28, 40);
    part = vaPartType2cSpawnFadeScaleLifetime_Metropolis((UyaQuadword *)position, velocity, duration,
        alpha, color, step, 273000.0f, size, 1.0f, 0.0f, 0.0f);
    if (part) {
        part[2] = D_00293034[0][0];
        part[3] = alpha == 127 ? 72 : 68;
    }
}
