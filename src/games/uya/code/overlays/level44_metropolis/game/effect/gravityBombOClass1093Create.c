// shelf-compile-profile: g8_opt_stack_vu0_spawnargs_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    char pad[24];
    int type;
    Vector velocity;
    char gap[4];
    int id, timer;
    float step;
    char skip[16];
    Vector origin;
} State;

typedef struct {
    char pad[16];
    Vector pos;
    unsigned char mode;
    char gap[15];
    unsigned char alpha, active;
    short count;
    unsigned short flags;
    char skip[50];
    State *state;
    char rest[76];
    void *owner;
} Moby;

extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern void gravityBombOClass1093EmitSpawnParticles_Metropolis(float *, int);

Moby *gravityBombOClass1093Create_Metropolis(const float *origin, const float *direction,
        const UyaQuadword *pos, int id, void *owner, int type)
{
    Vector offset;
    Moby *moby = vaMobyCreateFunc_Metropolis(0x1093, 128);

    if (moby) {
        State *state = moby->state;
        float *point = moby->pos;
        register int count __asm__("$4") = 255;
        register int alpha __asm__("$6") = 255;
        register int active __asm__("$3") = 1;

        moby->owner = owner;
        __asm__ ("" : "+r"(alpha));
        moby->count = count;
        moby->mode = 0;
        moby->alpha = alpha;
        moby->active = active;
        moby->flags |= 0x41;

        vecNormalizeToLength_Metropolis(state->velocity, direction, 0.13333334f);
        *(UyaQuadword *)point = *pos;
        vecNormalizeToLength_Metropolis(offset, state->velocity, -1.5f);
        storeLoadedSumXYZ(state->origin, origin, offset);

        __asm__ ("" : "+r"(state) : "m"(*(UyaQuadword *)state->origin), "f"(0.05f));
        state->step = 0.05f;
        state->id = id;
        state->type = type;
        state->timer = 20;
        gravityBombOClass1093EmitSpawnParticles_Metropolis(point, type);
    }
    return moby;
}
