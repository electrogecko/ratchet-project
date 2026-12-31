// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8
// shelf-hoist-only: D_001D7BC0

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 level[15];
    float previous;
} Thresholds;

typedef struct {
    float current;
    short duration;
} Timer;

extern float D_00249E80[];
extern float D_001D7BC0;
extern void chunkMobyUpdate_Metropolis(u8 *);
extern void mobyAnimGetBlendShapeRange_Metropolis(u8 *, int *, int *);
extern float randomSignedFloatRange_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float randomFloatRange_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern u8 *chunkSpawn_Metropolis(u8 *, int, int, int, UyaQuadword *, UyaQuadword *, float *, u8, int, int, int, float, float);
extern void soundPlayGlobalDefinition_Metropolis(int, int, int);

typedef struct {
    u8 pad[124];
    u16 bits;
    u8 pad2[44];
    short objectClass;
} Moby;

int mobyUpdateTimedThresholdBits_Metropolis(Moby *moby, Thresholds *t, Timer *timer)
{
    float velocity[4] __attribute__((aligned(16)));
    int mask, other, i, bit;
    int played = 0;

    if (t->previous == 0.0f && timer->current != 0.0f) {
        int i, bit;
        float value;
        u8 level;

        mobyAnimGetBlendShapeRange_Metropolis((u8 *)moby, &mask, &other);
        value = timer->current;
        if (value < 0.0f)
            value = 0.0f;
        level = (int)(value / timer->duration * 255.0f);
        for (i = 0; i < 15; i++) {
            bit = 1 << i;
            if ((bit & mask) && t->level[i] && t->level[i] < level)
                moby->bits |= bit;
        }
    }

    if (timer->current < t->previous) {
        float value = timer->current;
        u8 level;
        if (value < 0.0f)
            value = 0.0f;
        level = (int)(value / timer->duration * 255.0f);
        for (bit = 1, i = 0; i < 15; i++, bit <<= 1) {
            if ((moby->bits & bit) && level < t->level[i]) {
                float angle = angleAddWrapPi_Metropolis(
                    randomSignedFloatRange_Metropolis(90.0f, 120.0f) * 0.017453292f, D_00249E80[86]);
                float speed = randomFloatRange_Metropolis(2.0f, 4.0f) * (1.0f / 60.0f);
                u8 *chunk;

                velocity[0] = vaFastCosf_Metropolis(angle) * speed;
                velocity[1] = vaFastSinf_Metropolis(angle) * speed;
                velocity[2] = 0.0f;
                velocity[2] = randomFloatRange_Metropolis(5.0f, 8.0f) * (1.0f / 60.0f);

                chunk = chunkSpawn_Metropolis((u8 *)moby, 1, moby->objectClass, i,
                    (UyaQuadword *)moby + 1, (UyaQuadword *)moby + 15,
                    velocity, 255, 180, 0, 128, D_001D7BC0, 15.0f);
                if (chunk)
                    *(void (**)(u8 *))(chunk + 100) = chunkMobyUpdate_Metropolis;

                /* A failed spawn still consumes this threshold. */
                moby->bits &= ~bit;
                if (!played)
                    soundPlayGlobalDefinition_Metropolis(7, 0, 0);
                played = 1;
            }
        }
    }

    t->previous = timer->current;
    return played;
}
