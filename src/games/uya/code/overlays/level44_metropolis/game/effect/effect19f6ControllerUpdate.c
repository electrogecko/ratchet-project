typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    char gap[416];
    int path, slots[3], state, count, pad, index, timer, rest[3], child, gap2, limit;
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

typedef struct { char pad[296]; int tick, pad2, count; } Game;

typedef struct { char pad[397]; signed char enabled; } Settings;

extern Settings *D_002417C0;
extern Game D_001A5E50;
extern Moby *D_002485DC;
extern int D_00242AB0;
extern int family2HostIsLocalOrMigratable_Metropolis(int);
extern void effectEmitImpactBurst_Metropolis(Moby *, int, void *, int, int, int, int, int, int, int,
                                                 float, float, float, float, float, float, float, float);
extern void vaSoundMobyPlayFunc_Metropolis(int, int, Moby *);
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
extern void effect19f6Update_Metropolis(void);
extern void effect19f6DeferredTargetSearch_Metropolis(void);
extern void effect19f6CreateFromEvent_Metropolis(void);
extern void effect109aUpdate_Metropolis(void);
extern void effect109aDeferredTargetSearch_Metropolis(void);
extern void effect109aCreateFromEvent_Metropolis(void);

static inline void installEffects(void)
{
    effectActorRegisterOClassCallbacks_Metropolis(
        0x19f6, effect19f6Update_Metropolis,
        effect19f6DeferredTargetSearch_Metropolis, effect19f6CreateFromEvent_Metropolis);
    effectActorRegisterOClassCallbacks_Metropolis(
        0x109a, effect109aUpdate_Metropolis,
        effect109aDeferredTargetSearch_Metropolis, effect109aCreateFromEvent_Metropolis);
}

static inline void resetController(Moby *m, Controller *c)
{
    c->timer = 0;
    m->state = 0;
    c->count = 0;
    c->state = 1;
    /* The retail clear covers the controller state as well as the slots. */
    memFill32_Metropolis(c->slots, 0, 72);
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
        0, func_197588(2), D_001A5E50.tick + 500, 0x19f6, packet));
    *out++ = m - D_002485DC;
    *packet = (char *)out - (char *)packet;
    c->state = 2;
    installEffects();
    c->timer = 0;
    restore(m);
}

void effect19f6ControllerUpdate_Metropolis(Moby *m)
{
    Controller *c = m->ctrl;

    if (c->path == -1 && !m->state) {
        if (!D_002417C0->enabled) {
            if (c->child != -1)
                vaMobyDeleteFunc_Metropolis(&D_002485DC[c->child]);
            vaMobyDeleteFunc_Metropolis(m);
            return;
        }
        mobyRegisterTrackedMoby_Metropolis(m, -1);
        m->state = 38;
        c->state = 2;
        installEffects();
        if (c->child != -1)
            mobyRegisterTrackedMoby_Metropolis(&D_002485DC[c->child], -1);
        m->flags = (m->flags | 0x41) & ~0x1000;
        m->data = 0;
        soundStopHandlesForOwner_Metropolis(m, 1);
        return;
    }

    if (!c->state) {
        if (!D_002417C0->enabled) {
            if (c->child != -1)
                vaMobyDeleteFunc_Metropolis(&D_002485DC[c->child]);
            vaMobyDeleteFunc_Metropolis(m);
            return;
        }
        mobyRegisterTrackedMoby_Metropolis(m, -1);
        installEffects();
        c->state = 1;
        m->pos[2] = collSampleRaisedPointLineHit_Metropolis(m->pos, 0, 0, 0.5f);
        m->alpha = 255;
        m->flags = (m->flags | 0x41) & ~0x1000;
        m->data = 0;
        soundStopHandlesForOwner_Metropolis(m, 1);
        if (c->child != -1) {
            mobyRegisterTrackedMoby_Metropolis(&D_002485DC[c->child], -1);
            D_002485DC[c->child].flags |= 0x41;
            D_002485DC[c->child].flags &= ~0x1000;
            D_002485DC[c->child].data = 0;
            soundStopHandlesForOwner_Metropolis(&D_002485DC[c->child], 1);
        }
    } else if (family2HostIsLocalOrMigratable_Metropolis(m - D_002485DC)) {
        if (c->state == 1) {
            int *packet;

            if (c->limit == 1 && D_001A5E50.count >= 3) {
                vaMobyDeleteFunc_Metropolis(m);
                return;
            }
            packet = family2ObjectAllocOutgoingPacket_Metropolis();
            if (!packet)
                return;
            sendCreate(m, c, packet);
        }
    } else if (c->state == 1) {
        if (c->limit == 1 && D_001A5E50.count >= 3) {
            vaMobyDeleteFunc_Metropolis(m);
            return;
        }

        installEffects();
        c->timer = 0;
        {
            register int state __asm__("$4") = 2;

            c->state = state;
        }
        restore(m);
    }

    if (m->state == 37) {
        effectEmitImpactBurst_Metropolis(m, 15, &D_00242AB0, 255, 180, 0, 0, 35, 0, 3,
                                         3.f, 7.f, 4.f, 7.f, -1.f, -1.f, 1.f, 1.f);
        vaSoundMobyPlayFunc_Metropolis(2, 0, m);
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
