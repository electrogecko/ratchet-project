// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    char pad[32];
    unsigned char state;
} Target;

typedef struct {
    char pad[992];
    Target *current;
    char pad1[8452];
    Target *cached;
    char pad2[88];
    int index, team;
} Player;

extern int D_002412AC;
extern float *mobyGetPVarStateObject_Metropolis(Target *);
extern Target *mobyFindBestTargetWithinDistanceAndAngleLimits_Metropolis(
    float *, float *, float, float, float, float, float, int, float *, int, int, int, int, int, int);

Target *playerResolveOrRefreshCachedTargetMoby_Metropolis(
    Player *player, float *position, float *direction, float a, float b, float c, float d,
    float e, int flags)
{
    float result;

    if (player->index % 2 != D_002412AC % 2)
        return player->cached;

    if (player->current && player->current->state != 254 && player->current->state != 253) {
        float *state = mobyGetPVarStateObject_Metropolis(player->current);
        if (state && *state > 0.0f)
            return player->current;
    }

    player->cached = mobyFindBestTargetWithinDistanceAndAngleLimits_Metropolis(
        position, direction, a, b, c, d, e, player->team, &result, 0, 0, 0, flags, 0, 1);
    return player->cached;
}
