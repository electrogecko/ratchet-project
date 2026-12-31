// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    char pad[160];
    float pos[4], pad1[2], yaw;
    char pad2[516];
    float ground;
    char pad3[144];
    int timer;
} Player;
typedef float Vector[4] __attribute__((aligned(16)));

extern float angleAddWrapPi_Metropolis(float, float);
extern float angleSubWrapPi_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern float randomFloatRange_Metropolis(float, float);
extern void vaPartType2eSpawnRiseDampedFade_Metropolis(float *, float *, float *, float, float);
extern int randomIntMod_Metropolis(int);

void playerEmitWalkRiseDampedParticlePair_Metropolis(Player *player, int range, int delay)
{
    Vector velocity, pos;
    int i;

    if (++player->timer <= delay)
        return;

    for (i = 0; i < 2; ++i) {
        float angle;
        float size;

        if (!i)
            angle = angleAddWrapPi_Metropolis(player->yaw, 0.785398f);
        else
            angle = angleSubWrapPi_Metropolis(player->yaw, 0.785398f);

        velocity[0] = vaFastCosf_Metropolis(angle) * 0.0100000007f;
        velocity[1] = vaFastSinf_Metropolis(angle) * 0.0100000007f;
        velocity[2] = 0;
        pos[0] = player->pos[0] + velocity[0] * 18.0f;
        pos[1] = player->pos[1] + velocity[1] * 18.0f;
        pos[2] = player->ground;
        velocity[0] -= vaFastCosf_Metropolis(player->yaw) * 0.025000002f;
        velocity[1] -= vaFastSinf_Metropolis(player->yaw) * 0.025000002f;
        size = randomFloatRange_Metropolis(0.4f, 0.5f);
        vaPartType2eSpawnRiseDampedFade_Metropolis(pos, velocity, &player->ground, size, i == 0 ? 2.0f : -2.0f);

        if (range)
            player->timer = randomIntMod_Metropolis(range);
        else
            player->timer = 0;
    }
}
