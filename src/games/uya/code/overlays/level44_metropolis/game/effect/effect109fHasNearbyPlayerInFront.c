// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
// shelf-hoist-only: D_001DBB6C D_001DBB68 D_001DBB70

typedef struct {
    char pad[892];
    int nearby;
} State;

typedef struct {
    char pad[16];
    float pos[4];
    char gap[72];
    State *state;
    char gap2[140];
    float yaw;
} Moby;

typedef struct {
    char pad[9508];
    Moby *moby;
} Player;

extern int D_002412AC;
extern Player *D_002494A0[8];
extern float D_001DBB6C, D_001DBB68, D_001DBB70;
extern float vecDistance3_Metropolis(float *, float *);
extern float vaFastArcTan_Metropolis(float, float);
extern float angleAbsDelta_Metropolis(float, float);

int effect109fHasNearbyPlayerInFront_Metropolis(Moby *moby)
{
    State *state = moby->state;
    int i;

    if ((D_002412AC & 7) != (((int)moby >> 8) & 7))
        return state->nearby;

    for (i = 0; i < 8; ++i) {
        float distance;
        Moby *other;
        float angle;

        if (!D_002494A0[i])
            continue;
        distance = vecDistance3_Metropolis(D_002494A0[i]->moby->pos, moby->pos);
        if (distance > D_001DBB6C)
            continue;
        if (distance <= D_001DBB68) {
            state->nearby = 1;
            return 1;
        }

        other = D_002494A0[i]->moby;
        angle = vaFastArcTan_Metropolis(other->pos[0] - moby->pos[0], other->pos[1] - moby->pos[1]);
        if (angleAbsDelta_Metropolis(angle, moby->yaw) <= D_001DBB70 * 0.017453292f) {
            state->nearby = 1;
            return 1;
        }
    }

    state->nearby = 0;
    return 0;
}
