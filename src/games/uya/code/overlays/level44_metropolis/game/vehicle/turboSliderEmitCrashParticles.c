// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DB450 D_001DB454

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    char pad[16];
    Vector pos;
} Moby;

extern float D_001DB450, D_001DB454;
extern struct { char gap[140]; u8 *frames; } D_00292FD8;
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, int, float);
extern float randomFloatRange_Metropolis(float, float);
extern void effectOClass0307CreateAtDefaultAnchor_Metropolis(float *, int, float, float);
extern void vaPartType2dSpawnMoveFadeAlpha_Metropolis(float *, float *, int, float, float);
extern float randomAngleRadians_Metropolis(void);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern u8 *vaPartType7fSpawnColorMoveFall_Metropolis(float *, float *, int, int, unsigned, unsigned, int, float, float, float);

void turboSliderEmitCrashParticles_Metropolis(Moby *obj, float *offset, int dust, int sparks, int bursts)
{
    Vector point, pos, velocity, spawn;
    int i, j, k;
    u8 *particle;
    float angle, radius, size, end;
    int life;

    *(UyaQuadword *)point = *(UyaQuadword *)obj->pos;
    point[3] = 5.f;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(point, 0, 32.f) <= 0)
        return;

    for (i = 0; i < bursts; i++) {
        storeLoadedSumXYZ(pos, offset, obj->pos);
        effectOClass0307CreateAtDefaultAnchor_Metropolis(pos, 3,
            randomFloatRange_Metropolis(D_001DB450 * .75f, D_001DB450 * 1.25f), 1.025f);
    }

    for (j = 0; j < dust; j++) {
        pos[0] = obj->pos[0] + offset[0] + randomFloatRange_Metropolis(-.3f, .3f);
        pos[1] = obj->pos[1] + offset[1] + randomFloatRange_Metropolis(-.3f, .3f);
        pos[2] = obj->pos[2] + offset[2];
        vaPartType2dSpawnMoveFadeAlpha_Metropolis(pos, offset + 2, -1,
            randomFloatRange_Metropolis(.3f, .6f) * D_001DB450 * .5f, 5250.f);
    }

    for (k = 0; k < sparks; k++) {
        register unsigned gray __asm__("$8"), faded __asm__("$9");
        angle = randomAngleRadians_Metropolis();
        radius = randomFloatRange_Metropolis(.033333335f, .100000009f);
        velocity[0] = vaFastCosf_Metropolis(angle) * radius;
        velocity[1] = vaFastSinf_Metropolis(angle) * radius;
        velocity[2] = randomFloatRange_Metropolis(.083333336f, .13333334f);

        /* Retail uses X velocity for both horizontal spawn offsets. */
        spawn[0] = obj->pos[0] + offset[0] + velocity[0] * 8.f;
        spawn[1] = obj->pos[1] + offset[1] + velocity[0] * 8.f;
        spawn[2] = obj->pos[2] + offset[2] - randomFloatRange_Metropolis(0.f, .2f);
        life = randomIntRangeInclusive_Metropolis(60, 120);
        size = D_001DB454 * 210000.f;
        end = randomFloatRange_Metropolis(D_001DB454 * .5f, D_001DB454) * 210000.f;

        gray = 0x80800000;
        faded = 0x800000;
        __asm__ ("" : "+r"(gray), "+r"(faded));
        particle = vaPartType7fSpawnColorMoveFall_Metropolis(spawn, velocity, life, 2,
            gray | 0x8080, faded | 0x8080, 0, size, end, 10.f);
        __asm__ ("" : : "r"(velocity), "r"(spawn));
        if (particle) {
            particle[3] = 68;
            particle[2] = D_00292FD8.frames[0];
        }
    }
}
