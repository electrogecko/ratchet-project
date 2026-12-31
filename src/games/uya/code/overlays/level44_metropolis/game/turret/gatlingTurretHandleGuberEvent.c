#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct Moby Moby;

typedef struct { unsigned uid; int time, inactive, damaged; } Target;

typedef struct {
    char pad[48];
    float health;
    char gap[460];
    Vector point, last;
    Target tracking;
    Moby *target;
    char rest[80];
    int child[3], terrain[3], unused, pending;
} State;

struct Moby {
    char pad[16];
    Vector pos;
    u8 state, gap[15], alpha, pad2;
    unsigned short range, flags;
    char pad3[50];
    State *ctrl;
    char pad4[44];
    void *data;
    char pad5[68];
    Vector up;
    char pad6[16];
};

typedef struct { unsigned header; int tick; } Event;

typedef struct { char pad[16]; float scale; } Info;

typedef struct { char pad[88]; float scores[8]; } Game;

extern Game D_0034F2E0;
extern Moby *D_002485DC;
extern int D_00242AB0;
extern void guberEventReadBytes_Metropolis(Event *, void *, int);
extern Moby *gatlingTurretResolveTargetUidOrHandle_Metropolis(unsigned);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern Info *mobyGetPVarStateObject_Metropolis(Moby *);
extern void vecScale_Metropolis(float *, float *, float);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, int, float);
extern void vaSoundMobyPlayFunc_Metropolis(int, int, Moby *);
extern void sharedEffectBurstCreate_Metropolis(float *, int, int, int, int, int, int, int,
        int, int, int, int, int, int, int, int, int, int, int, int,
        int, int, int, int, int, int, float, float, float, float);
extern void mobySpawnImpactEffectUnlessStateObjectActive_Metropolis(
    Moby *, int, char *, int, int, int, float, float, float, float, float, float, float, int, int);
extern void soundStopHandlesForOwner_Metropolis(Moby *, int);
extern void mobyTerrainInstanceMarkNearestDirty_Metropolis(Moby *, int);

static inline void hide(Moby *m)
{
    m->data = 0;
    m->flags = (m->flags | 0x41) & ~0x1000;
    soundStopHandlesForOwner_Metropolis(m, 1);
}

static inline void hideChild(State *s, int i)
{
    if (s->child[i] >= 0) {
        Moby *child = &D_002485DC[s->child[i]];

        hide(child);
        mobyTerrainInstanceMarkNearestDirty_Metropolis(child, s->terrain[i]);
    }
}

void gatlingTurretHandleGuberEvent_Metropolis(Moby *m, Event *event)
{
    State *s = m->ctrl;
    Target *t = &s->tracking;
    union { Vector point; u8 scores[8]; } data;
    float damage;
    int idleState = 1;

    s->pending = 0;

    switch (event->header & 15) {
    case 0:
        /* Ignore tracking events older than the last accepted target. */
        if (!t->inactive) {
            int tick = event->tick + (event->header >> 13);

            if (tick > t->time) {
                t->time = tick;
                guberEventReadBytes_Metropolis(event, t, 4);
                if (s->tracking.uid != 0xffffffffU) {
                    Info *info;

                    s->target = gatlingTurretResolveTargetUidOrHandle_Metropolis(s->tracking.uid);
                    if (!s->target)
                        goto lost;

                    if (m->state == idleState || m->state == 4)
                        mobySetStateAndRememberPrevious_Metropolis(m, 2, -1);
                    *(UyaQuadword *)s->point = *(UyaQuadword *)s->target->pos;
                    info = mobyGetPVarStateObject_Metropolis(s->target);
                    if (info) {
                        vecScale_Metropolis(data.point, s->target->up, info->scale * -0.5f);
                        addOffset(s->point, s->point, data.point);
                    }
                    *(UyaQuadword *)s->last = *(UyaQuadword *)s->point;
                } else {
                    s->target = 0;
lost:
                    if (m->state != idleState)
                        mobySetStateAndRememberPrevious_Metropolis(m, 4, -1);
                }
            }
        }
        break;

    case 1: {
        Vector center;
        int i;

        guberEventReadBytes_Metropolis(event, data.scores, 8);
        for (i = 0; i < 8; i++)
            D_0034F2E0.scores[i] += data.scores[i];

        if (m->state != 5) {
            float *pos = m->pos;

            *(UyaQuadword *)center = *(UyaQuadword *)m->pos;
            center[3] = 3.5f;
            if (playerProbeNearestActiveCollisionVolume_Metropolis(center, 0, m->alpha) != -1) {
                vaSoundMobyPlayFunc_Metropolis(1, 0, m);
                sharedEffectBurstCreate_Metropolis(pos, 1, 25, 20, 20, 20, 45, 2,
                    1, 1, 1, 0, 1, 1, 0x1010000, 0, 0x388ef7, 25591,
                    0x407fff, 8447, 0x8fff, 0x3064ff, 0x7f60a0ff, 0x280000ff, 0x3064ff, 0,
                    2.f, 0.f, 0.f, 2.f);
                mobySpawnImpactEffectUnlessStateObjectActive_Metropolis(
                    m, 511, (char *)&D_00242AB0, 1, 35, 255,
                    -1.f, 3.f, 7.f, 6.f, 12.f, -1.f, -1.f, 180, 0);
            }
            mobySetStateAndRememberPrevious_Metropolis(m, 5, -1);
        }

        t->inactive = 1;
        t->damaged = event->tick;
        t->uid = 0xffffffffU;
        s->health = 0;
        s->target = 0;
        hide(m);
        hideChild(s, 0);
        hideChild(s, 1);
        hideChild(s, 2);
        break;
    }

    case 2: {
        int i;
        guberEventReadBytes_Metropolis(event, &damage, 4);

        guberEventReadBytes_Metropolis(event, data.scores, 8);
        for (i = 0; i < 8; i++)
            D_0034F2E0.scores[i] += data.scores[i];

        if (!t->inactive && event->tick > t->damaged) {
            register float amount __asm__("$f3") = s->health;
            register float value __asm__("$f0") = amount - damage;
            register float result __asm__("$f4") = value > 0.f ? value : 0.f;

            s->health = result;
        }
        break;
    }
    }
}
