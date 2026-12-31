typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Moby Moby;

typedef struct {
    char gap[48];
    float health;
    short amount;
    char gap2[570];
    Moby *child;
    char gap3[68];
    int path, pad[4], active, rest[8], mode;
    char gap4[84];
    int state, timer, rest2[4], latch;
    char gap5[108];
    float initial;
    int unused, delay;
} Controller;

struct Moby {
    char pad[16];
    float pos[4];
    u8 state, gap[15], alpha, gap2[3];
    u16 flags;
    char pad3[50];
    Controller *ctrl;
    char pad4[18];
    u8 attr, pad5[25];
    void *data;
    char pad6[92];
    float scale;
    int pad7;
};

typedef struct { char pad[397]; signed char enabled; } Settings;

typedef struct { char pad[296]; int tick; } Game;

typedef struct { char pad[136]; int attrs[0]; } Paths;

extern Settings *D_002417C0;
extern Moby *D_002485DC;
extern int D_001DBB44;
extern Paths *D_0034F4EC[];
extern Game D_001A5E50;
extern void vaMobyDeleteFunc_Metropolis(Moby *);
extern void mobyRegisterTrackedMoby_Metropolis(Moby *, int);
typedef void (*Action)(void);
extern void effectActorRegisterOClassCallbacks_Metropolis(int, Action, Action, Action);
extern void soundStopHandlesForOwner_Metropolis(Moby *, int);
extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern void mobySpawnInitFromSource_Metropolis(Moby *, Moby *);
extern float collSampleRaisedPointLineHit_Metropolis(float *, int, int, float);
extern void mobyGetJointWorldPosition_Metropolis(Moby *, int, float *);
extern int family2HostIsLocalOrMigratable_Metropolis(int);
extern int *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int func_197588(int);
extern int family2ObjectBuildPacketHeader_Metropolis(int, int, int, int, int *);
extern int vaCollMobysSphereFix_Metropolis(float *, int, int, int, float);
extern void effect109fUpdate_Metropolis(void);
extern void effect109fDeferredTargetSearch_Metropolis(void);
extern void effect109fCreateFromEvent_Metropolis(void);

static inline void installEffect(void)
{
    effectActorRegisterOClassCallbacks_Metropolis(
        0x109f, effect109fUpdate_Metropolis,
        effect109fDeferredTargetSearch_Metropolis, effect109fCreateFromEvent_Metropolis);
}

static inline void hide(Moby *m, Controller *c)
{
    m->data = 0;
    m->flags = (m->flags | 0x41) & ~0x1000;
    soundStopHandlesForOwner_Metropolis(m, 1);
    if (c->child) {
        c->child->flags |= 0x41;
        c->child->flags &= ~0x1000;
        c->child->data = 0;
        soundStopHandlesForOwner_Metropolis(c->child, 1);
    }
}

static inline void sendCreate(Moby *m, Controller *c, int *packet, int delay)
{
    int *out = (int *)((char *)packet + family2ObjectBuildPacketHeader_Metropolis(
        0, func_197588(2), D_001A5E50.tick + delay, 0x109f, packet));

    *out++ = m - D_002485DC;
    *out++ = c->path;
    *packet = (char *)out - (char *)packet;
}

static inline void resetController(Moby *m, Controller *c)
{
    m->state = 0;
    c->latch = 0;
    c->health = c->initial;
    c->amount = c->initial;
}

void effect109fControllerUpdate_Metropolis(Moby *m)
{
    Controller *c = m->ctrl;
    int *packet;

    if (c->path == -1 && !m->state) {
        if (!D_002417C0->enabled) {
            vaMobyDeleteFunc_Metropolis(m);
            return;
        }
        mobyRegisterTrackedMoby_Metropolis(m, -1);
        installEffect();
        {
            register int state __asm__("$3") = 38;

            m->state = state;
        }
        c->state = 2;
        hide(m, c);
        return;
    }

    if (!c->state) {
        register int attr __asm__("$18");

        if (!D_002417C0->enabled) {
            vaMobyDeleteFunc_Metropolis(m);
            return;
        }
        mobyRegisterTrackedMoby_Metropolis(m, -1);
        installEffect();
        {
            register int state __asm__("$3") = 1;

            c->state = state;
        }
        m->alpha = 255;
        attr = c->mode;
        {
            register int usePath __asm__("$2") = (unsigned)attr < 2;

            if (!usePath)
                attr = D_001DBB44;
            else
                attr = D_0034F4EC[0]->attrs[c->path];
        }

        if (!c->child || c->child->state == 254 || c->child->state == 253) {
            c->child = vaMobyCreateFunc_Metropolis(0x109e, 0);
            if (c->child)
                mobySpawnInitFromSource_Metropolis(c->child, m);
        }

        /* The retail path assumes child creation succeeded. */
        m->pos[2] = collSampleRaisedPointLineHit_Metropolis(m->pos, 0, 0, 0.5f);
        {
            register Moby *owner __asm__("$4") = m;
            register int joint __asm__("$5") = 0;

            __asm__("" : "+r"(joint));
            c->child->scale = m->scale;
            mobyGetJointWorldPosition_Metropolis(owner, joint, c->child->pos);
        }
        {
            register int bits __asm__("$5") = (unsigned)attr << 4;
            register int color __asm__("$2") = (m->attr | 0x80) & 0x8f;

            m->attr = color | bits;
        }
        hide(m, c);
    } else if (family2HostIsLocalOrMigratable_Metropolis(m - D_002485DC)) {
        if (c->state == 1) {
            packet = family2ObjectAllocOutgoingPacket_Metropolis();
            if (!packet)
                return;
            sendCreate(m, c, packet, 500);
            c->state = 2;
            installEffect();
        }
    } else if (c->state == 1) {
        c->state = 2;
        installEffect();
    }

    if (m->state == 37) {
        c->active = 0;
        if (++c->timer > c->delay) {
            int hit = vaCollMobysSphereFix_Metropolis(m->pos, 1, 0, 0, 2.f);

            c->delay += 600;
            if (!hit) {
                resetController(m, c);
                if (family2HostIsLocalOrMigratable_Metropolis(m - D_002485DC)) {
                    packet = family2ObjectAllocOutgoingPacket_Metropolis();
                    if (!packet)
                        return;
                    sendCreate(m, c, packet, 5000);
                }
            }
        }
    }

    if (m->state == 39) {
        c->active = 0;
        c->timer++;
        resetController(m, c);
        packet = family2ObjectAllocOutgoingPacket_Metropolis();
        if (!packet)
            return;
        sendCreate(m, c, packet, 5000);
    }
}
