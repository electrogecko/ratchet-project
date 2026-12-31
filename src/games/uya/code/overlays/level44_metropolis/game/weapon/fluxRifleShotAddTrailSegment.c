// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector pos, point;
    float phase, scale, step, speed;
} Trail;


typedef struct {
    char pad[48];
    short count, timer;
    char pad2[6];
    unsigned char index;
} Shot;

typedef struct {
    char pad[104];
    Shot *shot;
} Moby;


extern Trail D_00389EE0[];
extern float angleWrapPiRange_Metropolis(float);
extern float randomFloatRange_Metropolis(float, float);
extern float randomSignedFloatRange_Metropolis(float, float);
extern void fluxRifleShotUpdateTrailSegment_Metropolis(Trail *, int);

void fluxRifleShotAddTrailSegment_Metropolis(Moby *moby, const UyaQuadword *source)
{
    Shot *shot = moby->shot;
    int n = shot->count;
    int slot = shot->index;
    int row = slot * 100 * sizeof(Trail);
    int off = n * sizeof(Trail);
    int origin = (int)&D_00389EE0[0].point;
    int base;
    float phase;
    Trail *item;

    base = origin - sizeof(Vector);
    *(UyaQuadword *)(row + off + origin) = *source;
    phase = angleWrapPiRange_Metropolis(n * 0.69813168f);

    /* Recompute the record address from the byte offsets after wrapping the angle. */
    __asm__ ("" : "+r"(off));
    item = (Trail *)(off + row + base);
    item->phase = phase;
    item->step = randomFloatRange_Metropolis(3.0f, 3.0f) * 0.017453292f;
    item->scale = 0.25f;
    item->speed = randomSignedFloatRange_Metropolis(0.01f, 0.2f) * 0.016666667f;
    fluxRifleShotUpdateTrailSegment_Metropolis((Trail *)(row + base), n);
    ++shot->count;
}
