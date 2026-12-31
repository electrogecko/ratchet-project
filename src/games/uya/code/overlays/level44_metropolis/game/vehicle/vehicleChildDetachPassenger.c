// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g16

#include "metropolis_vector.h"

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
typedef float Vector[4] __attribute__((aligned(16)));
struct Player {
    u8 pad[20];
    int (**methods)(Player *, int, int, int, int);
    u8 pad1[136];
    Vector position;
    u8 pad2[688];
    int cooldown;
    u8 pad3[3612];
    Vector camera;
    u8 pad4[412];
    float height;
    u8 pad5[1754], driving, pad6[9], active, pad7[2831];
    Moby *moby;
    Vehicle *vehicle;
    u8 pad8[24];
    int index, team, state;
    u8 pad9[40];
    Moby *last;
};
struct Vehicle {
    u8 pad[720];
    Moby *moby;
    int pad1;
    Player *pilot, *passenger;
    u8 pad2[38];
    short sequence;
};
typedef struct {
    int mode, pad, duration, pad1[4];
} Feedback;

extern Feedback D_003A18A0[];
extern float D_002440A0[4];
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);

void vehicleChildDetachPassenger_Metropolis(Vehicle *vehicle, Player *player, int clear)
{
    Vector offset;
    /* Retail reads this byte before testing the passenger address. */
    int driving = *(u8 *)((unsigned)player + 6666);

    vehicle->passenger = 0;

    if (player) {
        player->last = vehicle->moby;
        player->cooldown = 60;
        player->vehicle = 0;
        player->state = 0;
        player->methods[13](player, 0, 1, 0, 1);
        D_003A18A0[player->index].mode = 5;
        D_003A18A0[player->index].duration = 10;
        if (clear)
            player->driving = 0;
        else
            player->driving = driving;
        if (++vehicle->sequence >= 4)
            vehicle->sequence = 0;
        if (player->active) {
            vecNormalizeToLength_Metropolis(offset, D_002440A0, player->height);
            {
                UyaQuadword x, y;
                __asm__ volatile("lqc2 %0,%1" : "=j"(x) : "m"(*(UyaQuadword *)player->position));
                __asm__ volatile("lqc2 %0,%1" : "=j"(y) : "m"(*(UyaQuadword *)offset));
                __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(y));
                storeVector(player->camera, x);
            }
        }
    }

    if (vehicle->pilot)
        vehicle->moby->owner = vehicle->pilot->moby;
    else {
        vehicle->moby->flags &= ~8;
        vehicle->moby->flags &= ~16;
        vehicle->moby->owner = 0;
    }
}
