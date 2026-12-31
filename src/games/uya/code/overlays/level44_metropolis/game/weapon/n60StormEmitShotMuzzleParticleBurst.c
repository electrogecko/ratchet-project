// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g16

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vec[4] __attribute__((aligned(16)));

extern u8 *D_00292FD8[];
extern Vec D_00242AB0;
extern void vecScale_Metropolis(float *, const float *, float);
extern float randomSignedFloatRange_Metropolis(float, float);
extern int randomIntMod_Metropolis(int);
/* EE passes the sizes and gravity in f12-f14 and the final weight in t3. */
extern u8 *spawnMuzzleParticle(const float *, const float *, int, unsigned, int, int, int,
    float, float, float, int) __asm__("vaPartType55SpawnRepeatedOffsetBurst_Metropolis");

void n60StormEmitShotMuzzleParticleBurst_Metropolis(u8 *obj)
{
    Vec start, offset, step, point;
    int i;
    register float radius __asm__("$f13");
    float scale;
    u8 *p = *(u8 **)(obj + 104);

    if (*(short *)(p + 100))
        *(UyaQuadword *)start = *(UyaQuadword *)p;
    else
        *(UyaQuadword *)start = *(UyaQuadword *)(p + 16);

    scale = 0.2f;
    vecScale_Metropolis(offset, (float *)(obj + 208), -0.1f);
    {
        register UyaQuadword delta __asm__("vf1"), v __asm__("vf2");
        __asm__ ("lqc2 %0,%1" : "=j"(delta) : "m"(*(UyaQuadword *)offset));
        v = loadVector(start);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(v) : "j"(delta));
        storeVector(start, v);
    }
    vecScale_Metropolis(step, (float *)(obj + 224), 0.15f);
    storeLoadedSumXYZ(start, start, step);
    vecScale_Metropolis(step, (float *)(obj + 224), -1.0f / 30.0f);

    for (i = 8; i >= 0; i--) {
        int rotation;
        u8 *part;

        radius = 0.15f;
        __asm__ ("" : "+f"(radius));
        point[0] = start[0] + randomSignedFloatRange_Metropolis(0.0f, radius);
        radius = 0.15f;
        point[1] = start[1] + randomSignedFloatRange_Metropolis(0.0f, radius);
        radius = 0.15f;
        point[2] = start[2] + randomSignedFloatRange_Metropolis(0.0f, radius);

        rotation = randomIntMod_Metropolis(255);
        spawnMuzzleParticle(point, D_00242AB0, 4, 0x808080, rotation, 127, 127,
            scale * 210000.0f, scale * 210000.0f, 0.0f, 1);
        part = spawnMuzzleParticle(start, D_00242AB0, 4, 0x203080, rotation, 16, 16,
            262500.0f, 262500.0f, 0.0f, 1);
        if (part)
            part[2] = D_00292FD8[53][0];

        storeLoadedSumXYZ(start, start, step);
    }
}
