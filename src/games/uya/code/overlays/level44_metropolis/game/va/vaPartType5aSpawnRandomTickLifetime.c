// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern unsigned char *vaAllocPart_Metropolis(int type);
extern unsigned char *D_00293140[];

unsigned char *vaPartType5aSpawnRandomTickLifetime_Metropolis(const float *position, const float *direction, int ticks, float speed)
{
    float offset[4] __attribute__((aligned(16)));
    unsigned char *part = vaAllocPart_Metropolis(0x5A);

    if (part) {
        UyaQuadword delta;
        float *velocity = (float *)(part + 48);

        *(unsigned *)(part + 4) = 0x7FFFFFFF;
        *(unsigned *)(part + 12) = 0x7FFFFFFF;
        part[9] = 0x22;
        part[3] = 0x48;
        part[1] = 3;
        part[2] = D_00293140[0][0];
        *(UyaQuadword *)velocity = *(const UyaQuadword *)direction;
        velocity[3] = speed;
        *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)position;
        vecNormalizeToLength_Metropolis(offset, velocity, 0.9f);

        /* Store XYZ and the original W before writing the lifetime fields. */
        delta = loadVector(position);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(loadVector(offset)));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(part + 32)) : "j"(delta) : "memory");

        *(short *)(part + 10) = ticks;
        *(float *)(part + 28) = 0.05f;
        *(float *)(part + 44) = 2.0f;
        part[8] = *(short *)(part + 10) - 15;
    }
    return part;
}
