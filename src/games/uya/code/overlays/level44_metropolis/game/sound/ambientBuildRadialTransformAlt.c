#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    u8 pad[12];
    int volume;
    u8 gap[8];
    u8 mode;
    u8 rest[7];
} Sound;

extern Sound *D_002481EC;
extern u8 D_001FE1A0[], D_001FE280[];
extern float D_00249FC0[];
extern void vecTransformByMatrix3_Metropolis(float *, float *, float *);
extern float vecLength_Metropolis(float *);
extern int soundEvaluateAttenuationCurve_Metropolis(Sound *, int, float, float, float);
extern int vaFastDecTimeInt_Metropolis(int *);
extern int soundPlayAttachedToMoby_Metropolis(int, int, u8 *, int);
extern int randomIntMod_Metropolis(int);
extern void soundSetHandleVolume_Metropolis(int, int);
extern void soundStopHandle_Metropolis(int);

static inline float magnitude(float v)
{
    float result;
    __asm__ ("abs.s %0,%1" : "=f"(result) : "f"(v));
    return result;
}

void ambientBuildRadialTransformAlt_Metropolis(u8 *moby)
{
    int *state = *(int **)(moby + 8);
    float radius;
    Vector delta, extent, point, local;
    register UyaQuadword diff __asm__("vf2");
    u8 *slot;
    float limit, distance;

    __asm__ ("lqc2 %0,%1" : "=j"(diff) : "m"(D_00249FC0[0]));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(diff) : "j"(loadVector((float *)(moby + 64))));

    radius = *(float *)(moby + 12);
    extent[0] = radius;
    extent[1] = radius;
    extent[2] = radius;
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)delta) : "j"(diff) : "memory");
    delta[3] = 0.f;

    vecTransformByMatrix3_Metropolis(point, delta, (float *)(moby + 80));
    vecTransformByMatrix3_Metropolis(local, extent, (float *)(moby + 80));
    limit = vecLength_Metropolis(local);
    distance = vecLength_Metropolis(point);

    if (distance < limit) {
        int volume, mode = 16;

        if (magnitude(point[0]) <= 1.f && magnitude(point[1]) <= 1.f && magnitude(point[2]) <= 1.f)
            volume = D_002481EC[state[0]].volume;
        else {
            float closest;

            if (point[0] > 1.f)
                point[0] = 1.f;
            else if (point[0] < -1.f)
                point[0] = -1.f;
            if (point[1] > 1.f)
                point[1] = 1.f;
            else if (point[1] < -1.f)
                point[1] = -1.f;
            if (point[2] > 1.f)
                point[2] = 1.f;
            else if (point[2] < -1.f)
                point[2] = -1.f;

            closest = vecLength_Metropolis(point);
            volume = soundEvaluateAttenuationCurve_Metropolis(&D_002481EC[state[0]], 0, distance, closest, limit);
        }

        if (D_002481EC[state[0]].mode)
            mode = 20;

        /* Retail checks the slot even when the current handle is -1. */
        slot = (u8 *)((unsigned)D_001FE1A0 + (unsigned)state[4] * 128);
        if (*(u8 **)(slot + 256) != moby || !slot[208]) {
            if (vaFastDecTimeInt_Metropolis(state + 3)) {
                state[4] = soundPlayAttachedToMoby_Metropolis(state[0], mode, moby, volume);
                /* Rearm the delay even when the play call fails. */
                if (state[2] > 0) {
                    int delay = state[1] + randomIntMod_Metropolis(state[2] - state[1]);
                    state[3] = (int)(delay * 60.0f);
                }
            } else
                state[4] = -1;
        }

        if (state[4] != -1) {
            soundSetHandleVolume_Metropolis(state[4], volume);
            vecTransformByMatrix3_Metropolis(delta, point, (float *)(moby + 16));
            storeLoadedSumXYZ(delta, delta, (float *)(moby + 64));
            *(UyaQuadword *)(D_001FE280 + state[4] * 128) = *(UyaQuadword *)delta;
        }
    } else {
        if (state[4] != -1) {
            u8 *other = (u8 *)((unsigned)D_001FE1A0 + (unsigned)state[4] * 128);
            if (*(u8 **)(other + 256) == moby && other[208])
                soundStopHandle_Metropolis(state[4]);
        }
        state[4] = -1;
    }
}
