// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[9540];
    unsigned char index;
} Player;

typedef struct {
    char pad[16];
    Vector velocity;
    char gap[24];
    unsigned char mode, a, b, sent;
    Player *player;
} State;

typedef struct {
    char pad[16];
    Vector pos;
    char gap[72];
    State *state;
} Moby;

typedef struct {
    unsigned short id;
    unsigned char flags, size;
    int time;
    unsigned uid;
    float velocity[3], position[3];
} Packet;

extern struct {
    int pad, handle;
    char gap[288];
    int time;
    char gap2[68];
    int disabled;
    char gap3[1632];
    unsigned char source;
} D_001A5E50;
extern int D_00240760;
extern unsigned vaGuberGetUID_Metropolis(Moby *);
extern void func_14AD08(int, int, int, int, int, void *);

static inline void pack(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void fluxRifleShotSendImpactPacket_Metropolis(Moby *moby, Moby *target)
{
    Packet packet;
    Vector delta;
    State *state = moby->state;
    Player *player = state->player;

    packet.time = D_001A5E50.time;
    packet.id = 3;
    packet.size = 8;
    packet.flags = player->index | 0x40;
    if (state->mode == 1)
        packet.flags |= 0x80;

    packet.uid = vaGuberGetUID_Metropolis(target);
    if (packet.uid != 0xffffffff && target) {
        storeLoadedDifferenceXYZ(delta, moby->pos, target->pos);
        pack(packet.position, delta);
    } else {
        pack(packet.position, moby->pos);
    }

    pack(packet.velocity, state->velocity);
    if (!D_001A5E50.disabled)
        func_14AD08(D_001A5E50.source | 0x80, D_001A5E50.handle, -1, D_00240760, 36, &packet);
    state->sent = 1;
}
