// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: g_guberEventActiveHead
struct GuberEvent
{
    char pad0[0x4C];
    int sendTime;
    int target;
    unsigned char f54;
    unsigned char pending;
    short f56;
    struct GuberEvent *next;
};

struct NetCfg
{
    int f0;
    int f4;
    char pad8[0x120];
    int time;
    char pad12c[0x44];
    int offline;
    char pad174[0x660];
    unsigned char flags;
};

extern struct GuberEvent *g_guberEventActiveHead;
extern struct NetCfg D_1A5E50;
extern int D_249A74;
extern int D_00240758;
extern int guberEventGetPacketSize_Metropolis(struct GuberEvent *);
extern void func_14AD08(int, int, int, int, int, struct GuberEvent *);

void guberEventSendPending_Metropolis(void)
{
    struct GuberEvent *ev = g_guberEventActiveHead;
    while (ev != 0)
    {
        if (ev->pending != 0)
        {
            if (ev->sendTime > D_1A5E50.time)
            {
                ev = ev->next;
                continue;
            }
            if (ev->target != D_249A74 && D_1A5E50.offline == 0)
            {
                func_14AD08(D_1A5E50.flags | 0x40, D_1A5E50.f4, ev->target, D_00240758, guberEventGetPacketSize_Metropolis(ev), ev);
            }
            ev->pending = 0;
        }
        ev = ev->next;
    }
}
