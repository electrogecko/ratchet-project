// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DCD88

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    char gap[656];
    int path, slots[3], state, count, pad, index, timer, rest[108], group;
} Controller;

typedef struct { char pad[16]; void *data; char gap[48]; u16 flags; } Class;

typedef struct {
    char pad[16];
    float pos[4];
    u8 state, gap[3];
    Class *cls;
    char pad2[8];
    u8 alpha, gap2[3];
    u16 flags;
    char pad3[50];
    Controller *ctrl;
    char pad4[44];
    void *data;
    char pad5[100];
} Moby;

typedef struct { char pad[296]; int tick; char gap[60]; u8 online; } Game;

typedef struct { char pad[397]; signed char enabled; } Settings;

extern Settings *D_002417C0;
extern Game D_001A5E50;
extern short *D_0028EAA0[];
extern Moby *D_002485DC;
extern int D_001DCD88;
extern void vaMobyDeleteFunc_Metropolis(Moby *);
extern void mobyRegisterTrackedMoby_Metropolis(Moby *, int);
extern void soundStopHandlesForOwner_Metropolis(Moby *, int);
typedef void (*Action)(void);
extern void effectActorRegisterOClassCallbacks_Metropolis(int, Action, Action, Action);
extern float collSampleRaisedPointLineHit_Metropolis(float *, int, int, float);
extern int *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int func_197588(int);
extern int family2ObjectBuildPacketHeader_Metropolis(int, int, int, int, int *);
extern void memFill32_Metropolis(void *, int, int);
extern void effect1a91Update_Metropolis(void);
extern void effect1a91DeferredSpawnOrRelinkChild_Metropolis(void);
extern void effect1a91CreateFromEvent_Metropolis(void);
extern void effect1a1bUpdate_Metropolis(void);
extern void effect1a1bDeferredTargetSearch_Metropolis(void);
extern void effect1a1bCreateFromEvent_Metropolis(void);

static inline void installEffects(void)
{
    effectActorRegisterOClassCallbacks_Metropolis(
        0x1a91, effect1a91Update_Metropolis,
        effect1a91DeferredSpawnOrRelinkChild_Metropolis, effect1a91CreateFromEvent_Metropolis);
    effectActorRegisterOClassCallbacks_Metropolis(
        0x1a1b, effect1a1bUpdate_Metropolis,
        effect1a1bDeferredTargetSearch_Metropolis, effect1a1bCreateFromEvent_Metropolis);
}

static inline void trackGroup(Controller *c, int initial)
{
    short *p = D_0028EAA0[initial];
    int group;

    /* The high bit marks the last child, including a one-entry group. */
    while ((u8)(group = c->group) != 255 && group <= D_001DCD88 && p &&
           (p[-1] >= 0 || p == D_0028EAA0[group])) {
        Moby *child = &D_002485DC[*p & 0x7fff];

        if (!child)
            break;
        mobyRegisterTrackedMoby_Metropolis(child, -1);
        p++;
    }
}

static inline void resetController(Moby *m, Controller *c)
{
    c->timer = 0;
    m->state = 0;
    c->count = 0;
    c->state = 1;
    /* The retail clear covers the controller state as well as the slots. */
    memFill32_Metropolis(c->slots, 0, 472);
}

static inline void restore(Moby *m)
{
    Class *cls = m->cls;

    m->flags &= ~0x41;
    m->flags |= cls->flags & 0x1000;
    m->data = cls->data;
}

static inline void sendCreate(Moby *m, Controller *c, int *packet)
{
    int *out;

    out = (int *)((char *)packet + family2ObjectBuildPacketHeader_Metropolis(
        0, func_197588(2), D_001A5E50.tick + 500, 0x1a91, packet));
    *out++ = m - D_002485DC;
    *packet = (char *)out - (char *)packet;
    c->state = 2;
    installEffects();
    c->timer = 0;
    restore(m);
}

void effectPathControllerUpdate1a91And1a1b_Metropolis(Moby *m)
{
    Controller *c = m->ctrl;

    if (c->path == -1 && !m->state) {
        if (!D_002417C0->enabled) {
            vaMobyDeleteFunc_Metropolis(m);
            return;
        }
        mobyRegisterTrackedMoby_Metropolis(m, -1);
        m->state = 38;
        c->state = 2;
        m->data = 0;
        m->flags = (m->flags | 0x41) & ~0x1000;
        soundStopHandlesForOwner_Metropolis(m, 1);
        installEffects();
        {
            register int initial __asm__("$3") = c->group;

            c->index = -1;
            trackGroup(c, initial);
        }
        return;
    }

    if (!c->state) {
        if (!D_002417C0->enabled) {
            vaMobyDeleteFunc_Metropolis(m);
            return;
        }
        c->index = -1;
        mobyRegisterTrackedMoby_Metropolis(m, -1);
        c->state = 1;
        m->alpha = 255;
        installEffects();
        m->pos[2] = collSampleRaisedPointLineHit_Metropolis(m->pos, 0, 0, 0.5f) + 0.6f;
        trackGroup(c, c->group);
    } else if (D_001A5E50.online) {
        if (c->state == 1) {
            int *packet = family2ObjectAllocOutgoingPacket_Metropolis();

            if (!packet)
                return;
            sendCreate(m, c, packet);
        }
    } else if (c->state == 1) {
        installEffects();
        c->timer = 0;
        {
            register int state __asm__("$4") = 2;

            c->state = state;
        }
        restore(m);
    }

    if (m->state == 37) {
        vaMobyDeleteFunc_Metropolis(m);
        if (++c->timer > 500)
            resetController(m, c);
    }

    if (m->state == 39) {
        int *packet;

        resetController(m, c);
        packet = family2ObjectAllocOutgoingPacket_Metropolis();
        if (!packet)
            return;
        sendCreate(m, c, packet);
    }
}
