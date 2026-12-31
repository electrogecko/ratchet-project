// shelf-compile-profile: g8_opt_stack_fpu2_sqrtzero_ps2eeas_g8

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad;
    signed char handles[3];
    int reserved;
    float range;
    int unused, id;
    void *moby;
    int oclass;
    char gap[36];
    Vector start, end;
} Emitter;

extern unsigned char D_001FE1A0[];
extern float D_0024A040[];
extern int vaSoundPlayByOClassFunc_Metropolis(int, int, void *, int);
extern int vaSoundMobyPlayFunc_Metropolis(int, int, void *);
extern void vecProjectPointOntoLineSegment_Metropolis(float *, float *, float *, float *);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern void soundStopHandle_Metropolis(int);
extern void soundSetHandleVolume_Metropolis(int, int);

/* Handles index the sound pool in 128-byte steps. The offsets below
 * include the prefix of the pool, so sizeof(Slot) is not the stride. */
typedef struct {
    unsigned char pad[208], active, pad2[11];
    void *moby;
} Slot;

#define SLOT(id) ((Slot *)((unsigned)D_001FE1A0 + (unsigned)(id) * 128))
#define VALID(id, owner) ((id) != -1 && SLOT(id)->moby == (owner) && SLOT(id)->active)

void soundUpdateAmbientEmitterRecord_Metropolis(Emitter *state)
{
    Vector point;
    int i;
    float d, dist, t, factor;
    int volume;

    for (i = 0; i < 3; i++) {
        if (!VALID(state->handles[i], state->moby)) {
            if (state->oclass != -1)
                state->handles[i] = vaSoundPlayByOClassFunc_Metropolis(state->id, 28, state->moby, state->oclass);
            else
                state->handles[i] = vaSoundMobyPlayFunc_Metropolis(state->id, 28, state->moby);
        }
    }

    vecProjectPointOntoLineSegment_Metropolis(point, state->start, state->end, D_0024A040);
    d = vecDistanceSquared_Metropolis(point, D_0024A040);
    if (state->range * state->range < d) {
        /* Retail keeps separate compare and reset sentinels. */
        register signed char missing __asm__("$20") = -1;
        register signed char invalid __asm__("$19") = -1;
        for (i = 0; i < 3; i++) {
            if (state->handles[i] != missing &&
                SLOT(state->handles[i])->moby == state->moby &&
                SLOT(state->handles[i])->active)
                soundStopHandle_Metropolis(state->handles[i]);
            state->handles[i] = invalid;
        }
    } else {
        __asm__ ("sqrt.s %0,%1" : "=f"(dist) : "f"(d));
        factor = 0.0f;
        t = dist * (1.0f / state->range);
        if (t < 1.0f)
            factor = 1.0f - t;
        volume = (int)(factor * 1024.0f);

        if (VALID(state->handles[0], state->moby)) {
            soundSetHandleVolume_Metropolis(state->handles[0], volume);
            {
                register UyaQuadword value __asm__("$2");
                value = *(UyaQuadword *)point;
                *(UyaQuadword *)(D_001FE1A0 + state->handles[0] * 128 + 224) = value;
            }
        }

        if (VALID(state->handles[1], state->moby)) {
            soundSetHandleVolume_Metropolis(state->handles[1], volume);
            {
                register UyaQuadword value __asm__("$2");
                value = *(UyaQuadword *)state->start;
                *(UyaQuadword *)(D_001FE1A0 + state->handles[1] * 128 + 224) = value;
            }
        }

        if (VALID(state->handles[2], state->moby)) {
            soundSetHandleVolume_Metropolis(state->handles[2], volume);
            {
                register UyaQuadword value __asm__("$2");
                value = *(UyaQuadword *)state->end;
                *(UyaQuadword *)(D_001FE1A0 + state->handles[2] * 128 + 224) = value;
            }
        }
    }
}
