// shelf-compile-profile: g8_quadframe_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern unsigned char *vaAllocPart_Metropolis(int type);
extern int randomIntMod_Metropolis(int range);
extern unsigned char *D_00293148[];
extern float D_00249FC0[4];

unsigned char *vaPartType5cSpawnTwoPhaseScaleFade_Metropolis(
    const float *position, int duration, int color, int rotation, int spinArg,
    const float *velocity, int delay, int texture, short transition, int w,
    float size, float endSize)
{
    register int spin __asm__("$23") = spinArg;
    float delta[4] __attribute__((aligned(16)));
    unsigned char *part = vaAllocPart_Metropolis(0x5C);

    if (part) {
        unsigned char *state;
        float *motion;
        UyaQuadword point, direction;

        *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)position;
        *(float *)(part + 28) = w;

        state = part + 32;
        part[3] = 72;
        part[9] = 32;
        *(int *)(part + 4) = color;
        part[1] = 0;
        part[2] = D_00293148[0][texture];
        *(short *)(part + 10) = duration;
        *(float *)(part + 12) = size * 210000.0f;
        if (rotation == 0)
            part[8] = 64;
        else if (rotation == 1)
            part[8] = 90;
        else if (rotation == 2)
            part[8] = randomIntMod_Metropolis(255);

        *(float *)state = *(float *)(part + 12);
        *(float *)(state + 4) = endSize * 210000.0f;
        *(short *)(state + 8) = duration;
        state[10] = spin;
        state[11] = color >> 24;
        *(int *)(state + 24) = delay;
        *(short *)(state + 30) = transition;
        motion = (float *)(state + 12);
        motion[0] = velocity[0];
        motion[1] = velocity[1];
        motion[2] = velocity[2];

        point = loadVector((float *)(part + 16));
        /* The address of lane zero names the entire aligned vector. */
        __asm__ ("lqc2 %0,%1" : "=j"(direction) : "m"(D_00249FC0[0]));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(direction) : "j"(point));
        storeVector(delta, direction);
        vecNormalizeToLength_Metropolis(delta, delta, 0.9f);
        storeSumXYZ((float *)(part + 16), (float *)(part + 16), delta);
    }
    return part;
}
