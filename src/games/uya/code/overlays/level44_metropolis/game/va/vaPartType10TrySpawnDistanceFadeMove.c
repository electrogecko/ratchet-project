// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC938

#include "metropolis_quadword.h"

extern int randomIntMod_Metropolis(int limit);
extern unsigned char *vaAllocPart_Metropolis(int type);
extern int func_0019D650(void);
extern float D_002481C8;
extern float D_001DC938;
extern unsigned char *D_00293018[];

unsigned char *vaPartType10TrySpawnDistanceFadeMove_Metropolis(
    const float *position, const float *velocity, unsigned color, unsigned target,
    float scale, int ticks, int frame)
{
    unsigned char *part;
    float load;

    if (!ticks)
        return 0;

    /* Retail changes the source for the second test only after the first draw. */
    load = D_002481C8;
    if (load > 0.9f) {
        if (!randomIntMod_Metropolis(3))
            return 0;
        load = D_001DC938;
    }
    if (load > 0.95f && !randomIntMod_Metropolis(2))
        return 0;
    if (D_001DC938 > 1.0f && !randomIntMod_Metropolis(1))
        return 0;

    part = vaAllocPart_Metropolis(0x10);
    if (part) {
        unsigned char *state;

        *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)position;
        *(unsigned *)(part + 4) = color;
        part[1] = 0;
        *(float *)(part + 12) = scale;
        part[9] = 0x44;
        part[3] = 0x44;
        part[8] = func_0019D650();
        state = (unsigned char *)((unsigned)part + 32);
        part[2] = D_00293018[0][frame == 3 ? 0 : frame];
        *(short *)(part + 10) = ticks;
        *(short *)(state + 24) = ticks;
        *(float *)(state + 28) = scale;
        *(unsigned *)(state + 16) = color;
        *(unsigned *)(state + 20) = target;
        *(short *)(state + 26) = frame;
        *(UyaQuadword *)state = *(const UyaQuadword *)velocity;
        *(float *)(state + 12) = position[2] - 0.5f;
    }
    return part;
}
