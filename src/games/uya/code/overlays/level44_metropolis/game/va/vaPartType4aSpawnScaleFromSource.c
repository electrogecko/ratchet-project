// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern void vecTransformByMatrix4_Metropolis(float *out, const float *src, const void *matrix);
extern int func_0019D650(void);
extern void matrixTranspose3x3To4x4_Metropolis(float *out, const float *src);
extern unsigned char *D_00293100[];

unsigned char *vaPartType4aSpawnScaleFromSource_Metropolis(
    unsigned char *owner, const float *position, const float *velocity, unsigned char *source, int mode)
{
    unsigned char *part = vaAllocPart_Metropolis(0x4A);

    if (part) {
        float *state;

        part[9] = 0xA0;
        part[3] = mode ? 0x48 : 0x44;
        part[1] = 0;
        state = (float *)((unsigned)part + 32);
        part[2] = D_00293100[0][0];
        part[8] = func_0019D650();
        *(float *)(part + 12) = 0;
        *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)position;
        state[0] = velocity[0];
        state[1] = velocity[1];
        state[2] = velocity[2];

        if (owner) {
            float delta[4] __attribute__((aligned(16)));
            float inverse[16] __attribute__((aligned(16)));

            UyaQuadword value = loadVector(position);

            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(value) : "j"(loadVector((float *)(owner + 16))));
            __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)delta) : "j"(value) : "memory");

            clearQuadword(inverse);
            clearQuadword(inverse + 4);
            clearQuadword(inverse + 8);
            clearQuadword(inverse + 12);
            matrixTranspose3x3To4x4_Metropolis(inverse, (float *)(owner + 192));
            vecTransformByMatrix4_Metropolis(delta, delta, inverse);
            state[4] = delta[0];
            state[5] = delta[1];
            state[6] = delta[2];
        }
        *(unsigned char **)(state + 3) = owner;
        *(unsigned char **)(state + 7) = source;
        *(short *)(part + 10) = *(short *)(source + 12);
        *(unsigned *)(part + 4) = *(unsigned *)source;
    }
    return part;
}
