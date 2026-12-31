// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef unsigned char u8;
typedef struct Event {
    short weapon;
    u8 slot, flags;
    int time;
    char pad[24];
    struct Event *next;
    char gap[8];
    u8 frame, sequence;
    char tail[34];
} Event;
typedef struct {
    char pad[40];
    int weapon;
    char tail[36];
} Slot;
typedef struct {
    char pad[3121];
    u8 frame;
    char gap[2];
    int sequence;
} Remote;
typedef struct {
    char pad[1104];
    Slot slots[2];
    char gap[5412];
    u8 local;
    char tail[2883];
    Remote *remote;
} Player;
typedef struct {
    char pad[868];
    Event *head;
    Player *player;
} Queue;
extern int D_001A5E50[];
extern void memCopy_Metropolis(void *, void *, int);

int playerWeaponEventQueueHasReadyEvent_Metropolis(Queue *q, u8 slot, int filter, Event *out)
{
    Event *e;

    if (!q->head)
        goto fail;
    e = q->head;
    while (e) {
        if (e->slot == slot && (!filter || (e->flags & 12)))
            break;
        e = e->next;
    }
    if (!e)
        goto fail;
    if (e->time > D_001A5E50[74])
        goto fail;

    if (!q->player->local && (e->weapon == 6 || e->weapon == 12)) {
        int current = q->player->remote->sequence;
        int seq = e->sequence;
        int frame = e->frame;

        /* Sequence numbers wrap after 255. */
        if (current < seq && seq - current < 100)
            goto fail;
        if (seq < current) {
            int prior = current - 256;
            if (seq - prior < 100)
                return 0;
        }
        if (q->player->remote->sequence == seq && frame < q->player->remote->frame)
            goto fail;
    }
    goto checkWeapon;

fail:
    return 0;

checkWeapon:
    if (q->player->slots[slot].weapon != e->weapon)
        goto fail;
    if (out) {
        memCopy_Metropolis(out, e, sizeof(Event));
        out->slot = slot;
    }
    return e->flags;
}
