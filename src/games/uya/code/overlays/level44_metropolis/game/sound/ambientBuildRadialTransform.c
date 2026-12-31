// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

static inline float magnitude(float value)
{
    __asm__ ("abs.s %0,%0" : "+f"(value));
    return value;
}

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const float *matrix);
extern float D_00249FC0[4];
extern unsigned char D_001FE1A0[];
extern int vaFastDecTimeInt_Metropolis(int *timer);
extern int soundPlayAttachedToMoby_Metropolis(int id, int arg, char *moby, int volume);
extern float randomFloatRange_Metropolis(float low, float high);
extern int randomIntMod_Metropolis(int max);

void ambientBuildRadialTransform_Metropolis(unsigned char *moby)
{
    int *state = *(int **)(moby + 8);
    float radius;
    float local[5][4] __attribute__((aligned(16)));
    register UyaQuadword delta __asm__("vf2");
    unsigned char *slot;

    /* One aligned listener load. Keep the delta in vf2 until the radius is staged. */
    __asm__ ("lqc2 %0,%1" : "=j"(delta) : "m"(D_00249FC0[0]));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(loadVector((float *)(moby + 64))));

    radius = *(float *)(moby + 12);
    local[1][0] = radius;
    local[1][1] = radius;
    local[1][2] = radius;
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)local[0]) : "j"(delta) : "memory");
    local[0][3] = 0;
    vecTransformByMatrix3_Metropolis(local[2], local[0], (const float *)(moby + 80));
    vecTransformByMatrix3_Metropolis(local[3], local[1], (const float *)(moby + 80));

    if (magnitude(local[2][0]) <= magnitude(local[3][0]) + 1.0f &&
        magnitude(local[2][1]) <= magnitude(local[3][1]) + 1.0f &&
        magnitude(local[2][2]) <= magnitude(local[3][2]) + 1.0f) {
        /* As in the smaller region handler, retail probes handle -1 too. */
        slot = (unsigned char *)((unsigned)D_001FE1A0 + (unsigned)state[4] * 128);
        if (*(unsigned char **)(slot + 256) == moby && slot[208])
            return;
        if (vaFastDecTimeInt_Metropolis(state + 3)) {
            state[4] = soundPlayAttachedToMoby_Metropolis(state[0], 0, (char *)moby, 1024);
            if (state[4] != -1) {
                local[4][0] = randomFloatRange_Metropolis(-1.0f, 1.0f);
                local[4][1] = randomFloatRange_Metropolis(-1.0f, 1.0f);
                local[4][2] = randomFloatRange_Metropolis(-1.0f, 1.0f);
                vecTransformByMatrix3_Metropolis(local[4], local[4], (const float *)(moby + 16));
                storeLoadedSumXYZ(local[4], local[4], (float *)(moby + 64));
                *(UyaQuadword *)(D_001FE1A0 + state[4] * 128 + 224) = *(UyaQuadword *)local[4];
            }
            /* Rearm even if the playback request returned -1. */
            if (state[2] > 0) {
                int delay = state[1] + randomIntMod_Metropolis(state[2] - state[1]);
                state[3] = (int)(delay * 60.0f);
            }
            return;
        }
        state[4] = -1;
    }
}
