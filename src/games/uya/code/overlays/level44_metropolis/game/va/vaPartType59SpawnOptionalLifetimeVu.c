// shelf-compile-profile: g8_quadframe_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);
extern unsigned char *vaAllocPart_Metropolis(int type);
extern int randomIntMod_Metropolis(int range);
extern unsigned char *D_0029313C[];

unsigned char *vaPartType59SpawnOptionalLifetimeVu_Metropolis(
    const float *offset, unsigned char *owner, int color, int data,
    int texture, int durationArg, int modeArg, int layer, unsigned char flags, int extra,
    float size, float rate, float scale)
{
    register int duration __asm__("$20") = durationArg;
    register int mode __asm__("$22") = modeArg;
    float delta[4] __attribute__((aligned(16)));
    unsigned char *part = vaAllocPart_Metropolis(0x59);

    if (part) {
        unsigned char *state;
        float *local;

        part[1] = 0;
        part[9] = 68;
        part[3] = 72;
        *(int *)(part + 4) = color;
        *(float *)(part + 12) = size;
        part[8] = randomIntMod_Metropolis(255);

        state = part + 32;
        local = (float *)(state + 16);
        part[2] = D_0029313C[0][texture];
        *(short *)(part + 10) = duration;
        *(unsigned char **)state = owner;
        *(int *)(state + 4) = data;
        *(float *)(state + 8) = rate;
        state[12] = mode;
        state[13] = flags;
        *(UyaQuadword *)local = *(const UyaQuadword *)offset;
        *(float *)(state + 28) = scale;
        if (!texture)
            state[14] = 1;
        state[15] = extra;

        if (owner) {
            *(UyaQuadword *)(part + 16) = *(UyaQuadword *)(owner + 16);
            vecTransformByMatrix3_Metropolis(delta, local, owner + 192);
            storeSumXYZ((float *)(part + 16), (float *)(part + 16), delta);
            if (layer > 0)
                part[9] = ((layer >> 5) << 4) + 4;
            else
                part[9] = ((unsigned)(*(short *)(owner + 50) >> 5) << 4) + 4;
        } else {
            *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)offset;
        }
    }
    return part;
}
