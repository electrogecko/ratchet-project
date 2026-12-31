// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    char pad[16];
    float position[4];
    char pad1[17];
    unsigned char enabled;
    unsigned short pad2, flags;
} Orb;

typedef struct {
    char pad[160];
    float position[4];
} Player;

extern Orb *D_00260E28[32];
extern int D_002412AC;
extern int playerStateEventBitIsSet_Metropolis(Player *, int);
extern float vecDistance3Squared_Metropolis(float *, float *);
extern void playerQueueStateEventVariantNotification_Metropolis(Player *, int, int);

void playerDispatchNearbySwingshotOrbStateEvent_Metropolis(Player *player)
{
    int i;
    Orb *orb;

    if ((D_002412AC & 63) || !D_002412AC || playerStateEventBitIsSet_Metropolis(player, 8))
        return;

    for (i = 0; i < 32 && (orb = D_00260E28[i]); ++i) {
        if (!orb->enabled || (orb->flags & 1))
            continue;
        if (player->position[2] - orb->position[2] > 3.0f)
            continue;
        if (vecDistance3Squared_Metropolis(player->position, orb->position) < 289.0f)
            playerQueueStateEventVariantNotification_Metropolis(player, 8, 9);
    }
}
