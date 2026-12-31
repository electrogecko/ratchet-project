// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef unsigned char u8;

typedef struct Event {
    short weapon;
    u8 slot, type;
    int time;
    char pad[24];
    struct Event *next;
    char pad1[8];
    u8 frame, sequence, pad2[34];
} Event;

typedef struct {
    char pad[3121];
    u8 frame, pad1[2];
    int sequence;
} Session;

typedef struct {
    char pad[1144];
    struct { int id; char pad[76]; } slots[8];
    char pad1[4892];
    u8 local, pad2[2883];
    Session *session;
} Player;

typedef struct {
    char pad[864];
    u8 count, pad1[3];
    Event *head;
    Player *player;
} Queue;

extern int D_001A5F78[];
extern void playerTryConsumeGuardedWeaponAmmo_Metropolis(Player *, int, int);
extern void memCopy_Metropolis(void *, void *, int);

int playerWeaponEventQueuePopReadyEvent_Metropolis(Queue *q, u8 slot, int filter, Event *out)
{
    Event *e;
    register Player *player __asm__("$5");
    Event *prev;
    int local;
    register Player *current __asm__("$3");

    if (!q->head)
        goto unavailable;
    e = q->head;
    prev = 0;
    while (e->slot != slot || (filter && !(e->type & 12))) {
        prev = e;
        e = e->next;
        if (!e)
            return 0;
    }
    if (!e)
        goto unavailable;
    if (e->time > D_001A5F78[0])
        return 0;

    current = q->player;
    local = current->local;
    player = current;
    if (!local && (e->weapon == 6 || e->weapon == 12)) {
        int sequence = player->session->sequence;
        int next = e->sequence;
        int frame = e->frame;

        /* A short positive gap also counts across the 8-bit wrap. */
        if (sequence < next) {
            if (next - sequence < 100)
                return 0;
        }
        __asm__("" : : : "memory");
        if (next < sequence) {
            int last = sequence - 256;
            if (next - last < 100)
                return 0;
        }
        /* Retail reloads the session before comparing frame numbers. */
        __asm__("" : : : "memory");
        if (player->session->sequence == next && frame < player->session->frame)
            return 0;
    }

    /* Remove the event before checking the currently equipped slot. */
    if (prev)
        prev->next = e->next;
    else
        q->head = e->next;
    --q->count;
    e->slot = 255;
    if (!q->player->local && e->type == 8)
        playerTryConsumeGuardedWeaponAmmo_Metropolis(q->player, e->weapon, 1);

    if (q->player->slots[slot].id != e->weapon) {
unavailable:
        __asm__("" : : : "memory");
        return 0;
    }

    if (out) {
        memCopy_Metropolis(out, e, 80);
        out->slot = slot;
    }
    return e->type;
}
