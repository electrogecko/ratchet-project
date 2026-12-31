// shelf-compile-profile: g8_opt_stack_vu0_noczd_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern unsigned colorLerpFuncWrapper_Metropolis(unsigned from, unsigned to, float t);
/* Read-only view of the current gameplay mode for this update. */
extern const int D_002412A8;

void vaPartType4aUpdateScaleFromSource_Metropolis(unsigned char *part)
{
    float motion[4] __attribute__((aligned(16)));
    float local[4] __attribute__((aligned(16)));
    float world[4] __attribute__((aligned(16)));
    unsigned char *state = (unsigned char *)((unsigned)part + 32);
    unsigned char *source;
    int duration;
    int mode;

    if (!state)
        return;
    source = *(unsigned char **)(state + 28);
    duration = *(int *)(source + 12);
    *(float *)(part + 12) = (*(short *)(source + 8) *
        (duration - *(short *)(part + 10)) / duration + *(short *)(source + 10)) * 1000.0f;

    /* Retail initializes only XYZ in the two input vectors. */
    motion[0] = *(float *)(state + 0);
    motion[1] = *(float *)(state + 4);
    motion[2] = *(float *)(state + 8);
    vecScale_Metropolis(motion, motion, 0.98f);
    *(float *)(state + 0) = motion[0];
    mode = D_002412A8;
    *(float *)(state + 4) = motion[1];
    *(float *)(state + 8) = motion[2];

    if (!mode && *(unsigned char **)(state + 12)) {
        unsigned char *owner = *(unsigned char **)(state + 12);
        int status = owner[32];

        if (status == 254)
            goto invalid;
        if (status != 253) {
            local[0] = *(float *)(state + 16);
            local[1] = *(float *)(state + 20);
            local[2] = *(float *)(state + 24);
            addOffset(local, local, motion);
            *(float *)(state + 16) = local[0];
            *(float *)(state + 20) = local[1];
            *(float *)(state + 24) = local[2];
            vecTransformByMatrix3_Metropolis(world, local, owner + 192);
            storeLoadedSumXYZ((float *)(part + 16),
                              (float *)(*(unsigned char **)(state + 12) + 16), world);
        } else {
invalid:
            vaDeletePart_Metropolis(part);
            return;
        }
    } else {
        storeLoadedSumXYZ((float *)(part + 16), (float *)(part + 16), motion);
    }

    part[8]++;
    *(unsigned *)(part + 4) = colorLerpFuncWrapper_Metropolis(
        *(unsigned *)(source + 4), *(unsigned *)source,
        (float)*(short *)(part + 10) / *(int *)(source + 12));
    if (vaFastDecTimeShort_Metropolis((short *)(part + 10)))
        vaDeletePart_Metropolis(part);
}
