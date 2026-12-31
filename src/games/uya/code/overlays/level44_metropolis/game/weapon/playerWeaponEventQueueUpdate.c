// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct Event {
    u8 pad[2], status, type;
    int time;
    char pad1[24];
    struct Event *next;
} Event;

typedef struct {
    char pad[1112];
    u8 active, pad1[8427];
    int index;
} Player;

typedef struct {
    char pad[864];
    u8 count, pad1[3];
    Event *head;
    Player *player;
    short enabled, age, pending[2];
} Queue;

typedef struct {
    char pad[12];
    int time, size, zero, value;
    u8 type;
} Message;

extern struct {
    int pad, id;
    char pad1[288];
    int time;
    char pad2[68];
    int blocked;
    char pad3[1632];
    u8 flags;
} D_001A5E50;

extern int D_0024072C;
extern void func_14AD08(int, int, int, int, int, Message *);

void playerWeaponEventQueueUpdate_Metropolis(Queue *q)
{
    /* Only bytes 12 through 28 are set here. */
    Message msg;
    int i;
    Event *event;
    int remove = 0;

    for (i = 0; i < 2; ++i) {
        if (q->pending[i] != -1) {
            msg.type = 13;
            msg.value = (q->player->index << 16) | q->pending[i];
            msg.size = 16;
            msg.time = D_001A5E50.time;
            msg.zero = 0;
            if (!D_001A5E50.blocked)
                func_14AD08(D_001A5E50.flags | 64, D_001A5E50.id, -1, D_0024072C, 32, &msg);
            q->pending[i] = -1;
        }
    }

    if (!q->player->active)
        ++q->age;
    else
        q->age = 0;
    if (q->enabled && q->age > 60)
        q->enabled = 0;

    event = q->head;
    /* Retail reloads the timestamp for the expiry test. */
    if (!event || ((volatile Event *)event)->time > D_001A5E50.time)
        return;

    switch (event->type) {

    case 1:
        q->enabled = 1;
        q->age = 0;
        remove = 1;
        break;

    case 2:
        q->enabled = 0;
        q->age = 0;
        remove = 1;
        break;

    default:
        remove = D_001A5E50.time > event->time + 6000;
        break;
    }

    if (remove) {
        q->head->status = 255;
        q->head = q->head->next;
        --q->count;
    }
}
