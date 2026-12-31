typedef unsigned char u8;
typedef struct {
    char pad[188];
    u8 type;
} Moby;

typedef struct {
    char pad[720];
    Moby *moby;
    char pad1[52];
    float health;
    char pad2[24];
    int timer;
    char pad3[24];
} Vehicle;

typedef struct {
    unsigned uid;
    char pad[6672];
    u8 active;
    char pad1[2839];
    Vehicle *pending;
    char pad2[28];
    int state;
} Player;

extern int *D_002412A0;
extern Player *D_002494A0[8];
extern int D_001A5E50[], D_001DAAE8;
extern Vehicle D_00333EC0[];
extern void vehicleChildQueueGuberEvent_Metropolis(Vehicle *, unsigned, int, int);

void vehicleChildQueuePendingSeatAndDeathEvents_Metropolis(void)
{
    int i;

    for (i = 0; i < *D_002412A0; ++i) {
        int event;

        if (!D_002494A0[i] || !D_002494A0[i]->active)
            continue;

        event = 0;
        switch (D_002494A0[i]->state) {
        case 1:
        case 4:
            event = 0;
            break;
        case 2:
        case 3:
            event = 1;
            break;
        }

        if (event) {
            Player *player = D_002494A0[i];

            if (player->pending)
                vehicleChildQueueGuberEvent_Metropolis(player->pending, player->uid, event, D_001A5E50[91]);
            else
                player->state = 0;
        }
    }

    for (i = 0; i < D_001DAAE8; ++i) {
        Vehicle *vehicle = &D_00333EC0[i];

        if (vehicle && vehicle->moby && vehicle->health <= 0.0f) {
            int type = vehicle->moby->type;

            if (type != 7 && type != 9 && type != 11 && type != 10) {
                vehicle->timer = 0;
                vehicleChildQueueGuberEvent_Metropolis(vehicle, 0xffffffffu, 6, D_001A5E50[91]);
            }
        }
    }
}
