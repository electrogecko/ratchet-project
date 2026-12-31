// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef struct {
    char pad[9508];
    void *moby;
} Player;

typedef struct {
    char pad[16];
    float pos[4];
    int pad1[2];
    void *effect, *moby;
    int pad2;
    short type, state;
    int delay, time;
    Player *player;
    void *vehicle, *object;
    Player *source;
    unsigned targetId, sourceId;
    int id, weapon, flags, local;
} Event;

typedef struct {
    float pos[3];
    int time;
    unsigned source, target;
    int id;
    u8 type;
} Packet;

extern struct {
    int pad, id;
    char pad1[288];
    int time;
    char pad2[68];
    int blocked;
    char pad3[1632];
    u8 flags;
} D_001A5E50;

extern int D_0024072C, D_002412E0;
extern Event *vehicleWeaponNetEventAlloc_Metropolis(void);
extern Player *vaFindPlayerByHandle_Metropolis(unsigned);
extern void *vehicleChildFindByHandle_Metropolis(unsigned);
extern void *family2ObjectFindByUid_Metropolis(unsigned);
extern int func_197588(int);
extern void func_14AD08(int, int, int, int, int, Packet *);

int vehicleWeaponNetEventCreate_Metropolis(unsigned source, unsigned target, int type, int local,
    int id, int time, void *effect, float *pos)
{
    Event *event;
    Packet packet;

    if (type < 5)
        goto fail;
    event = vehicleWeaponNetEventAlloc_Metropolis();
    if (!event)
        return -1;

    event->type = type;
    event->local = local;
    if (pos) {
        float *dst = event->pos;
        dst[0] = pos[0];
        dst[1] = pos[1];
        dst[2] = pos[2];
        dst[3] = 0;
    } else {
        clearQuadword(event->pos);
    }

    event->sourceId = source;
    if (!((source >> 24) & 15)) {
        event->source = vaFindPlayerByHandle_Metropolis(source);
        if (event->source)
            event->moby = event->source->moby;
        else
            event->moby = 0;
    }

    event->targetId = target;
    event->player = 0;
    event->vehicle = 0;
    event->object = 0;
    if (((target >> 24) & 15) == 0)
        event->player = vaFindPlayerByHandle_Metropolis(target);
    else if (((target >> 24) & 15) == 3)
        event->vehicle = vehicleChildFindByHandle_Metropolis(target);
    else if (((target >> 24) & 15) == 2)
        event->object = family2ObjectFindByUid_Metropolis(target);

    event->weapon = 0x106d;
    event->flags = 0;
    if (local) {
        event->effect = effect;
        event->delay = D_002412E0;
        event->state = 0;
        event->time = D_001A5E50.time;
        event->id = func_197588(1);

        /* The 32-byte send leaves the final three padding bytes untouched. */
        packet.type = type;
        packet.id = event->id;
        packet.source = source;
        packet.target = target;
        {
            float *src = event->pos;
            packet.pos[0] = src[0];
            packet.pos[1] = src[1];
            packet.pos[2] = src[2];
        }
        packet.time = D_001A5E50.time;
        if (!D_001A5E50.blocked)
            func_14AD08(D_001A5E50.flags, D_001A5E50.id, -1, D_0024072C, 32, &packet);
    } else {
        event->state = 1;
        event->time = time;
        event->id = id;
        event->delay = 0;
    }

    return event->id;

fail:
    return -1;
}
