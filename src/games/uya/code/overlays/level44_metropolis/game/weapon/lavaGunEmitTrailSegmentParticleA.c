// shelf-compile-profile: g8_opt_stack_ps2eeas
// shelf-hoist-only: D_001DB1A8

#include "metropolis_quadword.h"

typedef struct { int values[2]; } TrailPair;
extern TrailPair D_00246A30[];
extern unsigned D_001DB1A8;
extern void *vaPartType6dSpawnDampedDrift_Metropolis(void *, float *, int, float);

void *lavaGunEmitTrailSegmentParticleA_Metropolis(unsigned char *moby, void *position)
{
    union {
        struct { UyaQuadword velocity; TrailPair pair; } fields;
        float lane[4];
    } args;
    unsigned char *state = *(unsigned char **)(moby + 104);
    void *part;
    float scale;
    unsigned address;

    clearQuadword(&args.fields.velocity);
    args.fields.pair = D_00246A30[0];
    scale = *(float *)(state + 64) * 0.25f;

    /* The signed remainder selects one of the two words at +16.
     * A negative odd counter reads the cleared fourth velocity lane. */
    address = (unsigned)&args + 4U * ((int)D_001DB1A8 % 2);
    part = vaPartType6dSpawnDampedDrift_Metropolis(position, args.lane,
        *(int *)(address + 16), scale * 0.1f);
    ++D_001DB1A8;
    return part;
}
