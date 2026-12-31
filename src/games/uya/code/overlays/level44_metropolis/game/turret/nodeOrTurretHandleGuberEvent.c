#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct Moby Moby;

typedef struct { unsigned uid; int inactive, damaged; } Target;

typedef struct {
    char pad[48];
    float health;
    char gap[120];
    int group;
    char gap2[336];
    Target tracking;
    char rest[16];
    int time;
    Moby *target;
    int unused, timer, team, node;
} State;

struct Moby {
    char pad[16];
    Vector pos;
    u8 state, group, gap[14], alpha, pad2[55];
    State *ctrl;
    char pad4[148];
};

typedef struct { unsigned header; int tick; } Event;

typedef struct { char pad[720]; Moby *moby; } Vehicle;

typedef struct Guber Guber;
struct Guber { char pad[20]; struct { int gap[4]; Moby *(*get)(Guber *); } *methods; };

typedef struct { char pad[9544]; int team; } Mission;

typedef struct { char pad[399]; signed char enabled; } Settings;

typedef struct { char pad[64]; int objects[2]; } Game;

extern Game *D_0034F4EC[];
extern Moby *D_002485DC;
extern short *D_0028EAA0[];
extern int D_001DCD88;
extern int D_00242AB0;
extern Settings *D_002417C0;
extern int *D_002412A0;
extern void guberEventReadBytes_Metropolis(Event *, void *, int);
extern Vehicle *vehicleChildFindByHandle_Metropolis(unsigned);
extern Guber *vaGuberGetObjectByUID_Metropolis(unsigned);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, int, float);
extern void sharedEffectBurstCreate_Metropolis(float *, int, int, int, int, int, int, int,
        int, int, int, int, int, int, int, int, int, int, int, int,
        int, int, int, int, int, int, float, float, float, float);
extern void effectEmitImpactBurst_Metropolis(
    float, float, Moby *, int, int *, float, float, float, int, float, float, int, int, int, int, float, int, int);
extern int vaSoundMobyPlayFunc_Metropolis(int, int, Moby *);
extern void soundMarkHandleFlag40_Metropolis(int, float *);
extern Mission *vaGetMissionDef_Metropolis(int);
extern void playerQueueStateEventNotification_Metropolis(Mission *, int);
extern void mobyAnimSetSequenceImmediate_Metropolis(Moby *, int, int);
extern void teamControlActivatePathNode_Metropolis(int, int);

static inline Moby *getMoby(unsigned uid)
{
    Guber *g = vaGuberGetObjectByUID_Metropolis(uid);

    if (g)
        return g->methods->get(g);
    return 0;
}

void nodeOrTurretHandleGuberEvent_Metropolis(Moby *m, Event *event)
{
    State *s = m->ctrl;
    Target *t = &s->tracking;
    int idle = 1;
    int action = event->header & 15;
    Vector center, sound;
    int damage, newTeam, index;

    if (action == 1)
        goto destroy;
    if (action == 0)
        goto acquire;
    if (action == 2)
        goto hit;
    if (action == 3)
        goto activate;
    return;

acquire:
    if (!t->inactive) {
        int tick = event->tick + (event->header >> 13);

        if (tick > s->time) {
            s->time = tick;
            guberEventReadBytes_Metropolis(event, t, 4);
            if (s->tracking.uid != 0xffffffffU) {
                if (((s->tracking.uid >> 24) & 15) == 3)
                    s->target = vehicleChildFindByHandle_Metropolis(s->tracking.uid)->moby;
                else
                    s->target = getMoby(s->tracking.uid);
                if (s->target) {
                    if (m->state == 1)
                        mobySetStateAndRememberPrevious_Metropolis(m, 2, -1);
                    else
                        mobySetStateAndRememberPrevious_Metropolis(m, 4, -1);
                    return;
                }
                if (s->node) {
                    if (m->state != 3)
                        mobySetStateAndRememberPrevious_Metropolis(m, 3, -1);
                } else if (m->state != 1)
                    mobySetStateAndRememberPrevious_Metropolis(m, 1, -1);
                s->timer = 0;
                return;
            }
            s->target = 0;
            if (s->node) {
                if (m->state != 3)
                    mobySetStateAndRememberPrevious_Metropolis(m, 3, -1);
            } else if (m->state != idle) {
                mobySetStateAndRememberPrevious_Metropolis(m, 1, -1);
            }
            s->timer = 0;
        }
    }
    return;

destroy:
    if (m->state != 7) {
        float *pos = m->pos;
        int count, skip;
        short *p;

        *(UyaQuadword *)center = *(UyaQuadword *)m->pos;
        center[3] = 3.5f;
        if (playerProbeNearestActiveCollisionVolume_Metropolis(center, 0, m->alpha) != -1) {
            int handle;

            sharedEffectBurstCreate_Metropolis(pos, 0, 5, 5, 5, 5, 5, 0,
                0, 1, 1, 0, 1, 1, 0x1010000, 0, 0x388ef7, 25591,
                0x407fff, 8447, 0x8fff, 0x3064ff, 0x7f60a0ff, 0x280000ff, 0x3064ff, 0,
                0.75f, 0.f, 0.f, 2.f);
            effectEmitImpactBurst_Metropolis(
                3.f, 6.f, m, 31, &D_00242AB0, 3.f, 6.f, -1.f, 255,
                -1.f, 1.f, 180, 0, 0, 35, 1.f, 0, 3);
            if (s->node)
                handle = vaSoundMobyPlayFunc_Metropolis(1, 0, m);
            else
                handle = vaSoundMobyPlayFunc_Metropolis(5, 0, m);
            *(UyaQuadword *)sound = 0;
            sound[2] = 1.f;
            soundMarkHandleFlag40_Metropolis(handle, sound);
        }
        mobySetStateAndRememberPrevious_Metropolis(m, 7, -1);

        /* Notify only for the first destroyed member of the group. */
        count = 0;
        p = D_0028EAA0[m->group];
        while (m->group != 255 && m->group <= D_001DCD88 && p &&
               (p[-1] >= 0 || p == D_0028EAA0[m->group])) {
            Moby *child = &D_002485DC[*p & 0x7fff];
            if (!child)
                break;
            if (child->state == 7)
                count++;
            p++;
        }

        if (count == 1) {
            skip = 0;
            if (D_002417C0 && !D_002417C0->enabled)
                skip = 1;
            if (!skip) {
                int team = s->team;

                if (team >= 0) {
                    if (team < 2) {
                        State *other = ((Moby *)((char *)D_002485DC +
                            ((unsigned)D_0034F4EC[0]->objects[team] << 8)))->ctrl;
                        int group;
                        short *entry;

                        entry = D_0028EAA0[other->group];
                        while ((u8)(group = other->group) != 255 && group <= D_001DCD88 && entry &&
                               (entry[-1] >= 0 || entry == D_0028EAA0[group])) {
                            Moby *child = &D_002485DC[*entry & 0x7fff];
                            if (!child)
                                break;
                            if (child == m) {
                                skip = 1;
                                break;
                            }
                            entry++;
                        }
                    }
                }
                if (!skip) {
                    register int i __asm__("$16");
                    register int *missionCount __asm__("$3");
                    register int length __asm__("$2");

                    for (i = 0; (length = *(missionCount = D_002412A0)), i < length; i++) {
                        Mission *mission = vaGetMissionDef_Metropolis(i);

                        if (mission->team == s->team)
                            playerQueueStateEventNotification_Metropolis(mission, 37);
                    }
                }
            }
        }
    }

    t->inactive = 1;
    t->damaged = event->tick;
    t->uid = 0xffffffffU;
    s->health = 0;
    mobyAnimSetSequenceImmediate_Metropolis(m, 0, 0);
    s->target = 0;
    return;

hit:
    guberEventReadBytes_Metropolis(event, &damage, 4);
    return;

activate:
    guberEventReadBytes_Metropolis(event, &newTeam, 4);
    guberEventReadBytes_Metropolis(event, &index, 4);
    teamControlActivatePathNode_Metropolis(newTeam, index);
}
