// shelf-compile-profile: g8_quadframe_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[16];
    Vector pos;
    char gap[224];
} Moby;
typedef struct {
    char pad[24];
    Moby *moby;
    int value;
    Vector point;
} Hit;
extern int D_002412A8, D_0024145C;
extern Hit D_0025BA00;
extern Vector D_0025BA40;
extern void *func_004C3A10(Moby *, int, float, float, float);
extern void mode8LifecycleNoop_Metropolis(void *, float *, int);
extern void guiScaleResolvedVector_Metropolis(char *, float *, float *, float);
extern int vaCollLineFix_Metropolis(float *, float *, int, Moby *, int);
extern int vaCollHotspot_Metropolis(void);
extern int vaFastDecTimeInt_Metropolis(int *);
extern void vecScale_Metropolis(float *, float *, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void mode8ClearSlotState_Metropolis(void *);

int playerResolveRelativeLineTrace_Metropolis(char *player, float *start, float *step, float *out, float *normal,
       Moby *ignore, int fallback, Moby **target, int *hotspot, int skip, float scale)
{
    Vector pos, delta, prev;
    Moby moby;
    int timer;
    void *state;
    int i;
    register float limit __asm__("$f21");
    int result = 0;

    if (D_002412A8)
        return 0;

    *(UyaQuadword *)moby.pos = *(UyaQuadword *)start;
    state = func_004C3A10(&moby, 0, 1.f, 1.f, 1.f);
    *(UyaQuadword *)pos = *(UyaQuadword *)start;
    *(UyaQuadword *)delta = *(UyaQuadword *)step;
    *(UyaQuadword *)prev = *(UyaQuadword *)start;
    for (i = 0; i < skip; i++) {
        mode8LifecycleNoop_Metropolis(state, delta, 0);
        storeLoadedSumXYZ(pos, pos, delta);
        *(UyaQuadword *)moby.pos = *(UyaQuadword *)pos;
        guiScaleResolvedVector_Metropolis(player, pos, delta, scale);
    }

    timer = 300;
    limit = 20.f;
    while (!vaFastDecTimeInt_Metropolis(&timer)) {
        int j, flags;

        *(UyaQuadword *)prev = *(UyaQuadword *)pos;
        for (j = 0; j < 10; j++) {
            mode8LifecycleNoop_Metropolis(state, delta, 0);
            storeLoadedSumXYZ(pos, pos, delta);
            *(UyaQuadword *)moby.pos = *(UyaQuadword *)pos;
            guiScaleResolvedVector_Metropolis(player, pos, delta, scale);
        }

        flags = D_0024145C == 48 ? 0 : 16;
        if (vaCollLineFix_Metropolis(prev, pos, flags | 2, ignore, 0)) {
            int spot = vaCollHotspot_Metropolis();
            if (D_0025BA00.value > 0 || spot != -1) {
                if (hotspot)
                    *hotspot = spot;
                *(UyaQuadword *)out = *(UyaQuadword *)D_0025BA00.point;
                break;
            }
        }

        if (__builtin_fabsf(start[2] - pos[2]) > limit) {
            timer = 0;
            break;
        }
    }

    if (timer) {
        vecScale_Metropolis(normal, D_0025BA40, 0.0009765625f);
        vecNormalizeToLength_Metropolis(normal, normal, 1.f);
        if (target)
            *target = ((Hit *)((unsigned)D_0025BA40 - 64))->moby;
        storeLoadedDifferenceXYZ(prev, out, (float *)(player + 9120));
        vecScale_Metropolis(prev, prev, 0.94f);
        result = 1;
        {
            /* Reload the player origin before the scaled displacement. */
            UyaQuadword b, v;
            __asm__ ("lqc2 %1,%2\n\tlqc2 %0,%3" : "=j"(v), "=j"(b)
                     : "m"(*(UyaQuadword *)(player + 9120)), "m"(*(UyaQuadword *)prev));
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(v) : "j"(b));
            storeVector(out, v);
        }
    } else if (fallback) {
        *(UyaQuadword *)out = *(UyaQuadword *)pos;
    }

    mode8ClearSlotState_Metropolis(state);
    return result;
}
