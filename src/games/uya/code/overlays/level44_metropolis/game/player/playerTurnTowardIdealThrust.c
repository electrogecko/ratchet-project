// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    char pad[184];
    float yaw;
    char pad1[3860];
    float ideal, velocity, turn;
    char pad2[820];
    int active;
    char pad3[1778];
    unsigned char space, switching;
    char pad4[2860];
    void *padRing;
} Player;

extern int vaPadRingBitsOn_Metropolis(int, int, int, void *);
extern int playerGetEquippedWeaponSlot_Metropolis(Player *);
extern void playerTurnTransformedTowardIdealThrust_Metropolis(Player *, float, float, float, int);
extern float springAngleToTarget_Metropolis(float *, float *, float, float, float, float, int);

void playerTurnTowardIdealThrust_Metropolis(Player *player, float speed, float damping, float limit, int mode)
{
    if (player->active &&
        (player->switching || vaPadRingBitsOn_Metropolis(40, 2, 0, player->padRing)) &&
        playerGetEquippedWeaponSlot_Metropolis(player) != 10) {
        if (speed < 0.2f)
            speed = 0.2f;
        if (limit < 0.87266469f)
            limit = 0.87266469f;
    }

    if (player->space)
        playerTurnTransformedTowardIdealThrust_Metropolis(player, speed, damping, limit, mode);
    else
        player->turn = springAngleToTarget_Metropolis(&player->yaw, &player->velocity,
                                                        player->ideal, speed, damping, limit, mode);
}
