// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct Moby Moby;
typedef struct Player Player;
typedef struct Vehicle Vehicle;
struct Moby {
    u8 pad[170];
    short oClass;
    u8 pad1[12];
    Moby *owner;
    u8 pad2[2], flags;
};
struct Player {
    u8 pad[20];
    int (**methods)(Player *, int, int, int, int);
    u8 pad1[6642], driving, pad2[2841];
    Moby *moby;
    Vehicle *vehicle;
    int seat, pad3;
    void *padRing;
    u8 pad4[16];
    int team, state;
};
struct Vehicle {
    u8 pad[720];
    Moby *moby;
    int pad1;
    Player *pilot, *passenger;
    u8 pad2[24];
    unsigned flags;
};

extern int vaGetLocalPlayerIndexForPlayer_Metropolis(Player *);
extern void playerSoundSilencePatternGroup_Metropolis(int, void *);
extern int playerStateEventBitIsSet_Metropolis(Player *, int);
extern void playerQueueStateEventNotification_Metropolis(Player *, int);

static inline void notify(Player *player, int event)
{
    if (!playerStateEventBitIsSet_Metropolis(player, event))
        playerQueueStateEventNotification_Metropolis(player, event);
}

void vehicleChildAttachPilot_Metropolis(Vehicle *vehicle, Player *player)
{
    int local = vaGetLocalPlayerIndexForPlayer_Metropolis(player);

    if (local >= 0)
        playerSoundSilencePatternGroup_Metropolis(0, player->padRing);

    vehicle->pilot = player;
    vehicle->flags &= ~0x42e;
    vehicle->moby->owner = player->moby;
    player->state = 5;
    player->vehicle = vehicle;
    player->seat = 0;
    player->methods[13](player, 49, 1, 0, 1);

    if (local >= 0 || !(vehicle->flags & 0x4000000))
        player->driving = 1;
    if (player->team == 0) {
        vehicle->moby->flags |= 16;
        vehicle->moby->flags &= ~8;
    } else if (player->team == 1) {
        vehicle->moby->flags |= 8;
        vehicle->moby->flags &= ~16;
    }

    if (vehicle->moby->oClass == 4220)
        notify(player, 26);
    else if (vehicle->moby->oClass == 4222)
        notify(player, 25);
    else if (vehicle->moby->oClass == 4290)
        notify(player, 7);

    if (local < 0)
        vehicle->flags |= 32;
    else
        vehicle->flags |= 4;
}
