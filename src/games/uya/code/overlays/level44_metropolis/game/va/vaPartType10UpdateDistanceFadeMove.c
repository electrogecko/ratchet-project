// shelf-compile-profile: g8_opt_stack_vu0_noczd_ps2eeas
// shelf-hoist-only: D_001DC938

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);

typedef struct {
    float gravity[4];
} FallTable;

extern const FallTable D_243650;
extern float D_001DC938;
extern float D_00249FC0[4];
extern unsigned colorLerpFuncWrapper_Metropolis(unsigned a, unsigned b, float t);
extern float vecDistance_Metropolis(const float *a, const float *b);
extern float randomFloatRange_Metropolis(float low, float high);
extern int randomIntRangeInclusive_Metropolis(int low, int high);
extern unsigned char *vaPartType10TrySpawnDistanceFadeMove_Metropolis(
    const float *position, const float *velocity, unsigned color, unsigned target,
    float scale, int ticks, int frame);

void vaPartType10UpdateDistanceFadeMove_Metropolis(unsigned char *part)
{
    float current[4] __attribute__((aligned(16)));
    FallTable table = D_243650;
    unsigned char *state = part + 32;
    float *position;
    int alpha;
    float distance;
    int frame;

    if (*(short *)(state + 26) == 3 && D_001DC938 > 0.95f)
        vaFastDecTimeShort_Metropolis((short *)(part + 10));
    if (vaFastDecTimeShort_Metropolis((short *)(part + 10)))
        goto done;

    position = (float *)(part + 16);
    *(unsigned *)(part + 4) = colorLerpFuncWrapper_Metropolis(
        *(unsigned *)(state + 20), *(unsigned *)(state + 16),
        (float)*(short *)(part + 10) / *(short *)(state + 24));
    alpha = *(int *)(part + 4) >> 24;
    distance = vecDistance_Metropolis(position, D_00249FC0);
    if (*(short *)(part + 10) < 6)
        alpha = alpha * *(short *)(part + 10) / 6;
    if (distance < 4.0f)
        goto done;
    if (distance < 8.0f)
        alpha = (int)(alpha * (distance - 4.0f) * 0.25f);
    *(unsigned *)(part + 4) = ((unsigned)alpha << 24) | (*(unsigned *)(part + 4) & 0xFFFFFF);

    advanceLoadedParticle(position, position, (float *)state);
    frame = *(short *)(state + 26);
    *(float *)(state + 8) -= table.gravity[frame];
    /* Retail snapshots the full position but tests height on the particle. */
    *(UyaQuadword *)current = *(UyaQuadword *)position;
    if (*(float *)(part + 24) < *(float *)(state + 12)) {
        if (frame == 1) {
            unsigned from = colorLerpFuncWrapper_Metropolis(0x7F000000, 0x7F182030,
                randomFloatRange_Metropolis(0.25f, 1.0f));
            unsigned to = colorLerpFuncWrapper_Metropolis(0, 0x5F5F5F,
                randomFloatRange_Metropolis(0.5f, 1.0f));
            float size;
            int duration;

            *(float *)(state + 8) = 0;
            size = randomFloatRange_Metropolis(200000.0f, 300000.0f);
            duration = randomIntRangeInclusive_Metropolis(90, 150);
            vaPartType10TrySpawnDistanceFadeMove_Metropolis(position, (float *)state, from, to,
                size, duration, 3);
        }
done:
        vaDeletePart_Metropolis(part);
    } else {
        part[8]++;
    }
}
