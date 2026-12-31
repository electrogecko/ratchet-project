// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);
extern void vecTransformByMatrix4_Metropolis(float *out, const float *src, const void *matrix);
extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);
extern int mobyDecrementPackedTimerByte_Metropolis(unsigned *value, int step);
extern float angleAddWrapPi_Metropolis(float a, float b);
extern void matrixFromEuler4x4_Metropolis(float *matrix, const float *angles);
extern unsigned char *vaPartType43SpawnColorStepChild_Metropolis(
    float scale, float step, void *owner, const float *position, int ticks, int mode,
    unsigned color, const float *velocity);

void vaPartType43UpdateColorStepChild_Metropolis(unsigned char *part)
{
    float offset[4] __attribute__((aligned(16)));
    float local[4] __attribute__((aligned(16)));
    float angles[4] __attribute__((aligned(16)));
    float transform[16] __attribute__((aligned(16)));
    unsigned char *state = part + 32;

    if (*(short *)(state + 28) == 0) {
        if (mobyDecrementPackedTimerByte_Metropolis((unsigned *)(part + 4), *(short *)(state + 26)))
            goto expire;
        if (*(unsigned char **)(state + 12)) {
            offset[0] = *(float *)(part + 32);
            offset[1] = *(float *)(state + 4);
            offset[2] = *(float *)(state + 8);
            vecScale_Metropolis(offset, offset, *(short *)(state + 24));
            storeLoadedSumXYZ((float *)(part + 16), (float *)(*(unsigned char **)(state + 12) + 16), offset);
        }
        return;
    }

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10)) ||
        (*(short *)(part + 10) < 10 && mobyDecrementPackedTimerByte_Metropolis((unsigned *)(part + 4), 16))) {
expire:
        vaDeletePart_Metropolis(part);
        return;
    }

    if (*(short *)(state + 28) == 1) {
        vaPartType43SpawnColorStepChild_Metropolis(
            0.0f, 0.0f, 0, (float *)(part + 16), 10, 0, *(signed char *)(part + 7), 0);
    } else {
        unsigned char *child;

        offset[0] = *(float *)state;
        offset[1] = *(float *)(state + 4);
        offset[2] = *(float *)(state + 8);
        child = vaPartType43SpawnColorStepChild_Metropolis(
            0.0f, 0.0f, *(void **)(state + 12), (float *)(part + 16),
            10, 0, *(signed char *)(part + 7), offset);
        if (child)
            *(short *)(child + 56) = *(short *)(state + 24);
    }

    if (*(short *)(state + 28) == 1) {
        /* Mode one assumes a live owner and stages only XYZ in both inputs. */
        *(UyaQuadword *)(part + 16) = *(UyaQuadword *)(*(unsigned char **)(state + 12) + 16);
        offset[0] = vaFastCosf_Metropolis(*(float *)(state + 16)) * 2.25f;
        offset[1] = vaFastSinf_Metropolis(*(float *)(state + 16)) * 2.25f;
        offset[2] = offset[0];
        offset[0] = 0;
        local[0] = vaFastCosf_Metropolis(*(float *)(state + 20)) * 0.28f;
        local[1] = vaFastSinf_Metropolis(*(float *)(state + 20)) * 0.28f;
        local[2] = local[0];
        local[0] = 0;
        clearQuadword(angles);
        angles[1] = *(float *)(state + 16);
        matrixFromEuler4x4_Metropolis(transform, angles);
        vecTransformByMatrix4_Metropolis(local, local, transform);
        {
            register UyaQuadword shift __asm__("vf2") = loadVector(local);
            UyaQuadword point = loadVector(offset);
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(shift));
            storeVector(offset, point);
        }
        vecTransformByMatrix3_Metropolis(offset, offset, *(unsigned char **)(state + 12) + 192);
        storeLoadedSumXYZ((float *)(part + 16), (float *)(part + 16), offset);
        *(float *)(state + 16) = angleAddWrapPi_Metropolis(*(float *)(state + 16), 0.0159988515f);
        *(float *)(state + 20) = angleAddWrapPi_Metropolis(*(float *)(state + 20), 0.072722055f);
    }
}
