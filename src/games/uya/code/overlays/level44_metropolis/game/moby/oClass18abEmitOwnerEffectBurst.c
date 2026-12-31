// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern float D_0025BA20[4], D_0025BA00[];
extern float vecLength3_Metropolis(const float *);
extern float vaFastArcTan_Metropolis(float, float);
extern float randomSignedFloatRange_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern float randomFloatRange_Metropolis(float, float);
extern void vecScale_Metropolis(float *, const float *, float);
extern void vaPartType13SpawnRotatingAlphaDecay_Metropolis(float *, float *);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void vaPartType15Spawn_Metropolis(float *, float *, int, int, int, int, float);
extern void oClass18abEmitParticleSpray_Metropolis(float *, int);

void oClass18abEmitOwnerEffectBurst_Metropolis(unsigned char *obj, unsigned char *owner)
{
    float direction[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    float pitch, angle;
    int i;
    register UyaQuadword center __asm__("vf1");
    UyaQuadword delta;

    if (!owner)
        return;
    if (owner[6676])
        *(UyaQuadword *)origin = **(UyaQuadword **)(owner + 9520);
    else
        *(UyaQuadword *)origin = *(UyaQuadword *)(owner + 9120);

    /* The split address operand names the first float of a full vector load. */
    delta = loadVector(origin);
    __asm__ ("lqc2 %0,%1" : "=j"(center) : "m"(*D_0025BA20));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(center));
    storeVector(direction, delta);
    pitch = -vaFastArcTan_Metropolis(vecLength3_Metropolis(direction), direction[2]);
    /* Retail computes yaw but uses pitch for both randomized angles. */
    (void)vaFastArcTan_Metropolis(direction[0], direction[1]);

    for (i = 0; i < 20; i++) {
        angle = angleAddWrapPi_Metropolis(randomSignedFloatRange_Metropolis(0, 3.14159265f), pitch);
        vecFromSphericalAngles_Metropolis(direction, 0.2f, angleAddWrapPi_Metropolis(randomSignedFloatRange_Metropolis(0, 3.14159265f), pitch), angle);
        vecScale_Metropolis(position, direction, randomFloatRange_Metropolis(1.0f, 3.0f));
        delta = loadVector(position);
        __asm__ ("lqc2 %0,%1" : "=j"(center) : "m"(*D_0025BA20));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(delta) : "j"(center));
        storeVector(position, delta);
        vaPartType13SpawnRotatingAlphaDecay_Metropolis(position, direction);
    }

    for (i = 0; i < 10; i++) {
        position[0] = D_0025BA00[8] + randomSignedFloatRange_Metropolis(0, 0.1f);
        position[1] = D_0025BA00[9] + randomSignedFloatRange_Metropolis(0, 0.1f);
        position[2] = D_0025BA00[10] + randomSignedFloatRange_Metropolis(0, 0.1f);
        angle = angleAddWrapPi_Metropolis(randomSignedFloatRange_Metropolis(0, 3.14159265f), pitch);
        vecFromSphericalAngles_Metropolis(direction, 0.05f, angleAddWrapPi_Metropolis(randomSignedFloatRange_Metropolis(0, 3.14159265f), pitch), angle);
        vaPartType15Spawn_Metropolis(position, direction, 0x4f007fff, 0x1fffffff, randomIntRangeInclusive_Metropolis(10, 20), 1, 20000.0f);
    }
    if (*(short *)(*(unsigned char **)(obj + 104) + 120) == 39)
        oClass18abEmitParticleSpray_Metropolis(D_0025BA20, 10);
}
