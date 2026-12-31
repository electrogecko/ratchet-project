// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    char pad[1140];
    int type, weapon;
    char pad1[4019];
    unsigned char override;
    char pad2[1495];
    unsigned char switching;
    char pad3[2656];
    float strength;
} Player;

extern void playerTurnTowardIdealThrust_Metropolis(Player *, float, float, float, int);

void playerGunTurnWalk_Metropolis(Player *player)
{
    float strength = player->strength;
    float speed, damping, limit;
    int weapon;

    if (player->strength == 1.0f)
        speed = 0.022f;
    else {
        speed = strength * 0.02f;
        if (speed > 0.022f)
            speed = 0.022f;
        if (speed < 0.01f)
            speed = 0.01f;
    }
    if (player->strength == 1.0f)
        limit = 0.093084231f;
    else {
        limit = strength * 0.063995406f;
        if (limit > 0.093084231f)
            limit = 0.093084231f;
        if (limit < 0.031997703f)
            limit = 0.031997703f;
    }
    damping = 0.27f;
    if (player->override) {
        speed = 0.035f;
        limit = 0.194895104f;
    }
    weapon = player->type == 2 ? player->weapon : -1;
    if ((weapon == 1 || weapon == 9) && player->switching && !player->override) {
        if (strength > 0.95f) {
            speed = 0.017f;
            damping = 0.18f;
            limit = 0.14544411f;
        } else {
            speed = strength * 0.009f;
            damping = 0.15f;
            limit = strength * 0.07853982f;
        }
    }
    playerTurnTowardIdealThrust_Metropolis(player, speed, damping, limit, 0);
}
