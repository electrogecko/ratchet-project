// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef union {
    UyaQuadword q;
    float v[4];
} Vector;

extern float D_0025BA40[];
extern float angleAddWrapPi_Metropolis(float, float);
extern int vaCollLineFix_Metropolis(float *, float *, int, u8 *, int);
extern void vecReflectAcrossNormalIfIncoming_Metropolis(float *, float *, float *);
extern float vecLength_Metropolis(float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void mobyEffectMotionOffsetAlongAxis_Metropolis(u8 *, float *, float *, float);
extern int randomIntMod_Metropolis(int);
extern float randomFloatRange_Metropolis(float, float);
extern void vaPartType04Spawn_Metropolis(float *, float *, int, int, int, int, int, int);
extern void vaMobyDeleteFunc_Metropolis(u8 *);
extern int vaFastDecTimeShort_Metropolis(short *);

void sharedParticle1a50Update_Metropolis(u8 *obj)
{
    u8 *p = *(u8 **)(obj + 104);
    Vector work, value;
    int i, quarter;

    *(float *)(obj + 240) = angleAddWrapPi_Metropolis(*(float *)(obj + 240), *(float *)(p + 16));
    *(float *)(obj + 244) = angleAddWrapPi_Metropolis(*(float *)(obj + 244), *(float *)(p + 20));

    if (*(int *)(p + 52)) {
        work.q = *(UyaQuadword *)(obj + 16);
        storeLoadedSumXYZ((float *)(obj + 16), (float *)(obj + 16), (float *)p);
        if (vaCollLineFix_Metropolis(work.v, (float *)(obj + 16), 16, obj, 0)) {
            vecReflectAcrossNormalIfIncoming_Metropolis((float *)p, (float *)p, D_0025BA40);
            vecNormalizeToLength_Metropolis((float *)p, (float *)p, vecLength_Metropolis((float *)p) * 0.8f);
        }
    } else {
        addLoadedOffset((float *)(obj + 16), (float *)(obj + 16), (float *)p);
    }

    mobyEffectMotionOffsetAlongAxis_Metropolis(obj, (float *)p, (float *)p,
        *(short *)(p + 30) * 0.0078125f * 0.00027777778f);

    if (*(int *)(p + 48) == 1 && randomIntMod_Metropolis(2)) {
        value.q = 0;
        value.v[0] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        value.v[1] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        value.v[2] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        work = value;
        vecNormalizeToLength_Metropolis(work.v, work.v, 0.016666668f);
        vaPartType04Spawn_Metropolis((float *)(obj + 16), work.v,
            *(int *)(p + (randomIntMod_Metropolis(4) << 2) + 32), 0, 45,
            *(short *)(p + 60), *(short *)(p + 62), *(int *)(p + 56));
    }

    if (*(int *)(p + 48) == 4 || *(int *)(p + 48) == 2) {
        float *origin = (float *)(obj + 16);
        int *colors = (int *)(p + 32);

        for (i = 2; i >= 0; i--) {
            value.q = 0;
            value.v[0] = randomFloatRange_Metropolis(-1.0f, 1.0f);
            value.v[1] = randomFloatRange_Metropolis(-1.0f, 1.0f);
            value.v[2] = randomFloatRange_Metropolis(-1.0f, 1.0f);
            work = value;
            vecNormalizeToLength_Metropolis(work.v, work.v, 0.016666668f);
            {
                int *color = colors + randomIntMod_Metropolis(4);
                vaPartType04Spawn_Metropolis(origin, work.v, *color, 0, 45,
                    *(short *)(p + 60), *(short *)(p + 62), *(int *)(p + 56));
            }
        }
    }

    if (*(float *)(obj + 16) < 0.0f || *(float *)(obj + 20) < 0.0f || *(float *)(obj + 24) < 0.0f) {
        vaMobyDeleteFunc_Metropolis(obj);
        return;
    }

    /* Fade against the remaining lifetime before decrementing the timer. */
    quarter = *(short *)(p + 26) / 4;
    if (*(short *)(p + 24) < quarter)
        *(float *)(obj + 44) = *(short *)(p + 28) * 0.0078125f * *(short *)(p + 24) / quarter;
    if (vaFastDecTimeShort_Metropolis((short *)(p + 24)))
        vaMobyDeleteFunc_Metropolis(obj);
}
