// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern unsigned char *D_00292FD8[];

unsigned char *vaPartType3bSpawnFollowedLifetime_Metropolis(
    const float *position, unsigned color, unsigned char rotation, int texture, int mode,
    int ticks, int follow, unsigned char *owner, float scale)
{
    unsigned char *part = vaAllocPart_Metropolis(0x3B);

    if (part) {
        unsigned char *state = (unsigned char *)((unsigned)part + 32);

        *(int *)(state + 16) = follow;
        *(unsigned char **)(state + 20) = owner;
        if (follow == 1 && owner)
            subtractLoadedOffset((float *)state, position, (float *)(owner + 16));

        *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)position;
        *(unsigned *)(part + 4) = color;
        part[9] = 0x21;
        part[3] = mode ? 0x44 : 0x48;
        part[8] = rotation;
        part[1] = 0;
        *(float *)(part + 12) = scale * 210000.0f;
        part[2] = D_00292FD8[texture][0];
        *(short *)(part + 10) = ticks;
    }
    return part;
}
