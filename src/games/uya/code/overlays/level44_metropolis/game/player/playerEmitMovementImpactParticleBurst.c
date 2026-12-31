// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[160];
    Vector pos;
    char pad1[528];
    float ground;
} Player;

extern void effectOClass0307CreateAtDefaultAnchor_Metropolis(float *, int, float, float);
extern float randomFloatRange_Metropolis(float, float);
extern void vaPartType2dSpawnMoveFadeAlpha_Metropolis(float *, float *, int, float, float);
extern float randomAngleRadians_Metropolis(void);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern int randomIntMod_Metropolis(int);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void vaPartType23SpawnGroundProbeFade_Metropolis(float *, float *, int, int);

void playerEmitMovementImpactParticleBurst_Metropolis(Player *player, int dust, int debris, int anchor)
{
    Vector velocity, pos;

    if (anchor) {
        *(UyaQuadword *)velocity = *(UyaQuadword *)player->pos;
        velocity[2] = player->ground;
        effectOClass0307CreateAtDefaultAnchor_Metropolis(velocity, 3, 2.25f, 1.025f);
    }

    if (dust > 0) {
        do {
            velocity[0] = player->pos[0] + randomFloatRange_Metropolis(-0.3f, 0.3f);
            velocity[1] = player->pos[1] + randomFloatRange_Metropolis(-0.3f, 0.3f);
            velocity[2] = player->ground;
            vaPartType2dSpawnMoveFadeAlpha_Metropolis(velocity, &player->ground, -1,
                randomFloatRange_Metropolis(0.3f, 0.6f), 5250.0f);
        } while (--dust);
    }

    if (debris > 0) {
        do {
            float angle = randomAngleRadians_Metropolis();
            float speed = randomFloatRange_Metropolis(0.0f, 0.050000004f);
            int type, life;

            velocity[0] = vaFastCosf_Metropolis(angle) * speed;
            velocity[1] = vaFastSinf_Metropolis(angle) * speed;
            velocity[2] = randomFloatRange_Metropolis(0.050000004f, 0.13333334f);
            pos[0] = player->pos[0] + velocity[0] * 8.0f;
            /* Both horizontal offsets use X velocity in retail. */
            pos[1] = player->pos[1] + velocity[0] * 8.0f;
            pos[2] = player->ground - randomFloatRange_Metropolis(0.0f, 0.2f);
            type = randomIntMod_Metropolis(2);
            life = randomIntRangeInclusive_Metropolis(90, 120);
            vaPartType23SpawnGroundProbeFade_Metropolis(pos, velocity, type, life);
        } while (--debris);
    }
}
