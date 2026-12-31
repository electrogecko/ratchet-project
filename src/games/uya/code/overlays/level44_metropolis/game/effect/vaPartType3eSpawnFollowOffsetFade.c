// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8
// shelf-hoist-only: D_001D7DF8

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern int randomIntMod_Metropolis(int limit);
extern float D_001D7DF8;
extern unsigned char *D_002930D0[];

unsigned char *vaPartType3eSpawnFollowOffsetFade_Metropolis(
    const UyaQuadword *position, int duration, int mode, int copy)
{
    unsigned char *part = vaAllocPart_Metropolis(0x3E);
    unsigned char *state;
    float fade;

    if (part) {
        *(UyaQuadword *)(part + 0x10) = *position;
        *(float *)(part + 0xC) = 30000.0f;
        *(unsigned *)(part + 4) = 0x7F7F4040;
        part[9] = 0x44;
        part[3] = 0x48;
        part[1] = 0;
        D_001D7DF8 = 30000.0f;
        state = part + 0x20;
        part[8] = randomIntMod_Metropolis(255);
        state[2] = mode;
        state[3] = copy;
        /* Only modes 0 and 1 select distinct table entries. */
        if (mode >= 2)
            mode = 0;
        part[2] = D_002930D0[0][mode];
        *(short *)(part + 0xA) = duration;
        fade = 127.0f / duration;
        *(short *)state = (int)fade;
    }
    return part;
}
