// shelf-compile-profile: g8_quadframe_eeas_loop6_g0

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern int func_0019D650(void);
extern unsigned char *D_00293014[];

unsigned char *vaPartType0fSpawnColorLerpMoveSpin_Metropolis(
    const UyaQuadword *position, const UyaQuadword *velocity, unsigned color, unsigned endColor,
    int duration, int step, int texture, int blend, int frame, float size)
{
    unsigned char *part;
    unsigned char *state;

    if (!duration)
        return 0;
    part = vaAllocPart_Metropolis(0xF);
    if (part) {
        *(UyaQuadword *)(part + 0x10) = *position;
        *(float *)(part + 0x1C) = frame;
        *(unsigned *)(part + 4) = color;
        part[9] = 0xA4;
        if (blend != -1)
            part[3] = blend;
        else
            part[3] = 0x48;
        part[1] = 0;
        *(float *)(part + 0xC) = size;
        part[8] = func_0019D650();
        if (texture == -1)
            part[2] = D_00293014[0][0];
        else
            part[2] = texture;
        *(short *)(part + 0xA) = duration;
        state = part + 0x20;
        *(short *)(state + 0x18) = duration;
        *(float *)(state + 0x1C) = size;
        *(unsigned *)(state + 0x10) = color;
        *(unsigned *)(state + 0x14) = endColor;
        *(short *)(state + 0x1A) = step;
        *(UyaQuadword *)state = *velocity;
        *(float *)(state + 0xC) = 0.00405555591f;
    }
    return part;
}
