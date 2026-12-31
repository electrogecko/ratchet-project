// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct {
    short weapon;
    u8 player, type;
    int time;
    unsigned id;
    int payload[6];
} Packet;
typedef struct Event {
    short weapon;
    u8 slot, type;
    int time;
    char pad[24];
    struct Event *next;
    Packet packet;
    char tail[8];
} Event;
typedef struct {
    char pad[170];
    short oClass;
} Moby;
typedef struct {
    Moby *moby;
    char pad[36];
    short weapon;
    char gap[38];
} Slot;
typedef struct {
    char pad[1384];
    int delay;
} Timing;
typedef struct {
    char pad[1104];
    Slot slots[2];
    char gap[5412];
    u8 local;
    char more[2847];
    Timing *timing;
    char tail[12];
    u8 id;
} Player;
typedef struct {
    char pad[64];
    Event events[10];
    u8 count;
    char unused[3];
    Event *head;
    Player *player;
} Queue;
typedef struct {
    char pad[4];
    short oClass;
    char gap[27];
    signed char upgrade;
    char gap1[78];
    void (*fill)(Moby *, Packet *);
    char tail[12];
} Config;
typedef struct {
    int unused, value;
    char pad[288];
    int time;
    char gap[68];
    int blocked;
    char tail[1632];
    u8 source;
} Game;
extern Config D_003BA090[];
extern Game D_001A5E50;
extern int D_00240760;
extern int playerHasWeaponUpgradeBit_Metropolis(Player *, int);
extern void func_14AD08(int, int, int, int, int, Packet *);

static inline Config *config(Player *player, int weapon)
{
    if (playerHasWeaponUpgradeBit_Metropolis(player, weapon))
        return &D_003BA090[D_003BA090[weapon].upgrade];
    return &D_003BA090[weapon];
}

void playerWeaponEventQueueEnqueue_Metropolis(Queue *q, u8 type, int time,
    short weapon, u8 slot, Packet *incoming)
{
    int i;
    register int missing __asm__("$21");

    if (q->count >= 10)
        return;

    for (i = 0, missing = -1; i < 10; i++) {
        Event *e, *prev;

        if (q->events[i].slot != 255)
            continue;
        e = &q->events[i];
        if (time == missing)
            time = D_001A5E50.time + (int)(q->player->timing->delay * 16.666666f);
        /* Keep the chosen entry live across the time calculation. */
        __asm__ ("" : : "r"(e));
        e->time = time;
        if (weapon == missing)
            e->weapon = q->player->slots[slot].weapon;
        else
            e->weapon = weapon;
        e->slot = slot;
        e->type = type;
        e->next = 0;

        if (q->player->local) {
            Packet packet;
            /* The callback owns the payload. Retail only initializes the header. */
            packet.weapon = e->weapon;
            packet.time = e->time;
            packet.type = type;
            packet.player = q->player->id;
            packet.id = 0xffffffff;

            if (config(q->player, e->weapon)->fill &&
                config(q->player, e->weapon)->oClass == q->player->slots[slot].moby->oClass) {
                config(q->player, e->weapon)->fill(q->player->slots[slot].moby, &packet);
                e->time = packet.time;
            }
            e->packet = packet;
            if (e->time != missing) {
                if (!D_001A5E50.blocked)
                    func_14AD08(D_001A5E50.source | 128, D_001A5E50.value,
                        -1, D_00240760, sizeof(packet), &packet);
            } else {
                e->time = D_001A5E50.time;
                e->packet.time = D_001A5E50.time;
            }
        } else if (incoming) {
            e->packet = *incoming;
        }

        /* Retail replaces the link here, leaving the new entry terminal. */
        prev = q->head;
        while (prev && prev->next && prev->next->time < e->time)
            prev = prev->next;
        if (!prev)
            q->head = e;
        else
            prev->next = e;
        q->count++;
        break;
    }
}
