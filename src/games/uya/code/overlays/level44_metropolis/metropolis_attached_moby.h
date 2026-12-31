#ifndef UYA_METROPOLIS_ATTACHED_MOBY_H
#define UYA_METROPOLIS_ATTACHED_MOBY_H

#include "metropolis_vector.h"

extern unsigned char *vaMobyCreateFunc_Metropolis(int oClass, int bytes);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern int vaCollLineFix_Metropolis(float *start, float *end, int mode, void *ignore, void *other);
extern int randomIntRangeInclusive_Metropolis(int low, int high);
extern void attachedMoby10adListAdd_Metropolis(unsigned char *moby);
extern void attachedMoby1080ListAdd_Metropolis(unsigned char *moby);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(unsigned char *moby);
extern float D_0025BA20[3][4];
extern int g_family2CurrentTick_Metropolis[];

static inline unsigned char *createAttachedMoby(int oClass,
                                                const unsigned char *source, const unsigned char *owner, int tick)
{
    float probe[4] __attribute__((aligned(16)));
    unsigned char *moby = vaMobyCreateFunc_Metropolis(oClass, oClass == 0x1080 ? 160 : 192);
    if (moby) {
        unsigned char *state;
        float seconds;
        float *position;

        moby[48] = 127;
        *(short *)(moby + 50) = 127;
        moby[49] = 1;
        state = *(unsigned char **)(moby + 104);
        *(UyaQuadword *)(moby + 16) = *(const UyaQuadword *)(source + 16);
        *(UyaQuadword *)(moby + 240) = *(const UyaQuadword *)(source + 240);
        *(float *)(moby + 240) = 0.0f;
        *(float *)(moby + 244) = 0.0f;
        position = (float *)(moby + 16);
        if (*(short *)(owner + 728)) {
            vecNormalizeToLength_Metropolis(position, (const float *)(owner + 64), 1.5f);
            addOffset(position, position, (const float *)(owner + 160));
        }

        /* Probe one unit above the spawn point and offset any hit along its normal. */
        *(UyaQuadword *)probe = *(UyaQuadword *)position;
        probe[2] += 1.0f;
        if (vaCollLineFix_Metropolis(probe, position, 2, 0, 0)) {
            vecNormalizeToLength_Metropolis(probe, D_0025BA20[2], 0.005f);
            addOffset(position, D_0025BA20[0], probe);
        }

        moby[32] = 0;
        *(short *)(state + 118) = 0;
        *(short *)(state + 116) = randomIntRangeInclusive_Metropolis(120, 300);
        *(int *)(state + 144) = 600;
        *(int *)(state + 148) = 30;
        *(int *)(state + 124) = 0;
        *(int *)(state + 152) = 0;
        *(int *)(state + 156) = *(int *)(owner + 9540);
        if (oClass == 0x1080) {
            moby[32] = 3;
            attachedMoby1080ListAdd_Metropolis(moby);
        } else {
            attachedMoby10adListAdd_Metropolis(moby);
        }
        *(int *)(moby + 152) = *(int *)(*(unsigned char **)(moby + 36) + 16);
        *(float *)(state + 136) = 1.0f;

        /* Negative delays use one nominal frame. */
        seconds = (tick - g_family2CurrentTick_Metropolis[0]) / 1000.0f;
        if (seconds < 0.0f)
            seconds = 0.017f;
        *(int *)(state + 128) = (int)(seconds * 60.0f);
        mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    }
    return moby;
}

#endif
