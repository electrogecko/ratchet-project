#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct { int a, b, c, d; } Settings;
extern int D_0024145C;
extern float D_002481CC, D_001DC388, D_001DC38C, D_001DC390;
extern int D_001DC394, D_001DC398, D_001DC39C, D_001DC3A0;
extern float randomFloatRange_Metropolis(float, float);
extern float randomAngleRadians_Metropolis(void);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern void vecScale_Metropolis(float *, float *, float);
extern int randomIntMod_Metropolis(int);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern u8 *sharedParticle1a50Create_Metropolis(float *, float *, int, int, int, int, Settings *, int, int, int, float, float);

void weaponImpactBurstEmitCoreParticles_Metropolis(u8 *obj, float *pos)
{
    register u8 *p __asm__("$17") = *(u8 **)(obj + 104);
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    Settings config __attribute__((aligned(16)));
    register Settings *settings __asm__("$20");
    float speed, yaw, pitch, gain, fall, quality;
    int color, enabled, mode;
    u8 *part;
    register float step __asm__("$f22") = 1.0f / 60.0f;

    *(UyaQuadword *)point = *(UyaQuadword *)pos;
    speed = randomFloatRange_Metropolis(3.f, 5.f) * step * D_001DC388;
    yaw = randomAngleRadians_Metropolis();
    pitch = randomFloatRange_Metropolis(.4363323152f, .7853981634f);
    {
        register float r __asm__("$f12") = speed;
        register float a __asm__("$f13") = yaw;
        __asm__ ("" : : "f"(r), "f"(a));
        vecFromSphericalAngles_Metropolis(velocity, r, a, pitch);
    }

    gain = *(float *)(p + 164);
    if (!p[190]) {
        register float low __asm__("$f12") = gain * 2.75f;
        register float high __asm__("$f13") = 3.75f;
        register float z __asm__("$f20");
        __asm__ ("" : : "f"(low));
        high = gain * high;
        z = __builtin_fabsf(velocity[2]);
        __asm__ ("" : : "f"(z), "f"(low), "f"(high));
        velocity[2] = z + randomFloatRange_Metropolis(low, high) * step;
        settings = &config;
    } else {
        /* Reuse the settings storage for the temporary direction. */
        register float *offset __asm__("$16") = (float *)&config;
        __asm__ ("" : : "r"(offset));
        settings = (Settings *)offset;
        vecScale_Metropolis(offset, (float *)p, randomFloatRange_Metropolis(gain * 2.75f, gain * 3.75f) * step);
        {
            UyaQuadword x, y;
            __asm__ volatile ("lqc2 %0,%1" : "=j"(x) : "m"(*(UyaQuadword *)(float *)&config));
            __asm__ volatile ("lqc2 %0,%1" : "=j"(y) : "m"(*(UyaQuadword *)velocity));
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(y));
            storeVector(velocity, x);
        }
    }
    if (*(int *)(p + 180) & 64)
        velocity[1] *= .35f;

    fall = 14.6f;
    color = 0;
    switch (D_0024145C) {
    case 32:
        color = randomIntMod_Metropolis(3) ? 0x96b3b4 : 0x699a9c;
        fall = *(float *)(p + 168);
        break;
    case 41:
        color = randomIntMod_Metropolis(3) ? 0x605129 : 0x5a523e;
        break;
    case 42:
        color = randomIntMod_Metropolis(3) ? 0x263438 : 0x273538;
        break;
    }

    quality = D_002481CC;
    config = (Settings){D_001DC394, D_001DC398, D_001DC39C, D_001DC3A0};
    enabled = 0;
    mode = 0;
    if (quality < .8f) {
        enabled = 1;
        if (!(*(int *)(p + 180) & 4))
            if (randomIntMod_Metropolis(3))
                mode = 1;
    }

    part = sharedParticle1a50Create_Metropolis(
        point, velocity, randomIntRangeInclusive_Metropolis(120, 150),
        mode, enabled, color, settings, 0, 40, 60, 1.f, fall);
    if (part) {
        float scale = randomFloatRange_Metropolis(D_001DC38C, D_001DC390);
        *(float *)(part + 44) = *(float *)(*(u8 **)(part + 36) + 36) * scale;
    }
}
