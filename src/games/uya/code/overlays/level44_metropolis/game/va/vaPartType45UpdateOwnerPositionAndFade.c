// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern float randomSignedFloatRange_Metropolis(float low, float high);

void func_00493CA0(unsigned char *part)
{
    unsigned char *state = part + 32;
    int mode;
    int frame;

    if (*(float *)(part + 16) < 2.0f || *(float *)(part + 16) > 1021.0f ||
        *(float *)(part + 20) < 2.0f || *(float *)(part + 20) > 1021.0f ||
        *(float *)(part + 24) < 2.0f || *(float *)(part + 24) > 1021.0f)
        goto expire;

    /* Modes 1 through 4 require a live owner. */
    mode = *(short *)(state + 22);
    if (mode == 1) {
        unsigned char *owner = *(unsigned char **)(state + 28);

        *(UyaQuadword *)(part + 16) = *(UyaQuadword *)(*(unsigned char **)(owner + 104) + 224);
    } else if (mode == 3) {
        unsigned char *owner = *(unsigned char **)(state + 28);

        *(UyaQuadword *)(part + 16) = *(UyaQuadword *)(*(unsigned char **)(owner + 104) + 240);
    } else if (mode == 2) {
        unsigned char *owner = *(unsigned char **)(state + 28);

        *(UyaQuadword *)(part + 16) = *(UyaQuadword *)(*(unsigned char **)(owner + 104) + 512);
    } else if (mode == 4) {
        unsigned char *owner = *(unsigned char **)(state + 28);

        *(UyaQuadword *)(part + 16) = *(UyaQuadword *)(owner + 16);
        *(float *)(part + 24) += 0.2f;
    } else {
        storeLoadedSumXYZ((float *)(part + 16), (float *)(part + 16), (float *)(part + 32));
    }

    if (*(float *)(part + 16) < 2.0f || *(float *)(part + 16) > 1021.0f ||
        *(float *)(part + 20) < 2.0f || *(float *)(part + 20) > 1021.0f ||
        *(float *)(part + 24) < 2.0f || *(float *)(part + 24) > 1021.0f)
        goto expire;

    /* The wrap step is 255, including when the sum is exactly 256. */
    frame = part[8];
    frame += (int)randomSignedFloatRange_Metropolis(0.0f, 64.0f);
    if (frame > 255)
        frame -= 255;
    part[8] = frame;
    if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
expire:
        vaDeletePart_Metropolis(part);
        return;
    }

    *(unsigned *)(part + 4) = ((unsigned)(int)(*(short *)(part + 10) *
        *(float *)(state + 16) * *(short *)(state + 20)) << 24) | *(unsigned *)(state + 24);
}
