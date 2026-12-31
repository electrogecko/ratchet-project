// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern float vecLength_Metropolis(const float *vector);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern unsigned char *vaAllocPart_Metropolis(int type);
extern unsigned char *D_002931A8[];

unsigned char *vaPartType74SpawnVectorOffsetScale_Metropolis(
    const float *position, const float *direction, int ticks, unsigned color, unsigned secondary,
    int rotation, int frame, float scale, float width, float distance, float step)
{
    float offset[4] __attribute__((aligned(16)));
    /* Retain the frame index across allocation. */
    register int textureFrame __asm__("$19") = frame;
    unsigned char *part = vaAllocPart_Metropolis(0x74);

    if (part) {
        float *state = (float *)((unsigned)part + 48);

        *(unsigned *)(part + 4) = color;
        *(unsigned *)(part + 12) = secondary;
        part[9] = 0x22;
        part[3] = 0x48;
        part[1] = 3;
        part[2] = D_002931A8[0][textureFrame];
        state[0] = vecLength_Metropolis(direction);
        *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)position;
        vecNormalizeToLength_Metropolis(offset, direction, distance);

        {
            UyaQuadword value = loadVector(position);

            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(value) : "j"(loadVector(offset)));
            __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(part + 32)) : "j"(value) : "memory");
        }

        *(short *)(part + 10) = ticks;
        *(float *)(part + 44) = width;
        part[8] = rotation;
        *(float *)(part + 28) = scale;
        state[1] = scale;
        state[2] = step;
        *(short *)(state + 3) = *(short *)(part + 10);
    }
    return part;
}
