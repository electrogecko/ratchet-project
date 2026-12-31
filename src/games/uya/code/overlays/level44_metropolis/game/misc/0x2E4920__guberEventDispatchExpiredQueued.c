// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: g_guberEventActiveHead
struct GuberEvent
{
    unsigned int header;
    int time;
    char pad08[0x48];
    int owner;
    unsigned char pad54;
    unsigned char hold;
    unsigned short pad56;
    struct GuberEvent *next;
};

struct GameTime
{
    char pad0[0x128];
    int now;
};

extern struct GuberEvent *g_guberEventActiveHead;
extern struct GameTime D_1A5E50;
extern int D_249A74;
extern void guberEventDispatchToObject_Metropolis(struct GuberEvent *);
extern void guberEventFree_Metropolis(struct GuberEvent *);

void guberEventDispatchExpiredQueued_Metropolis(void)
{
    struct GuberEvent *prev = 0;
    struct GuberEvent *ev = g_guberEventActiveHead;
    struct GuberEvent *ready = 0;
    while (ev != 0)
    {
        if (ev->hold == 0 && (int)(ev->time + (ev->header >> 13)) <= D_1A5E50.now)
        {
            struct GuberEvent *nxt = ev->next;
            if (prev == 0)
            {
                g_guberEventActiveHead = nxt;
            }
            else
            {
                prev->next = nxt;
            }
            ev->next = ready;
            ready = ev;
            ev = nxt;
        }
        else
        {
            prev = ev;
            ev = ev->next;
        }
    }
    while (ready != 0)
    {
        ev = ready;
        if (ready->owner == -1 || ready->owner == D_249A74)
        {
            guberEventDispatchToObject_Metropolis(ready);
        }
        ready = ready->next;
        guberEventFree_Metropolis(ev);
    }
}
