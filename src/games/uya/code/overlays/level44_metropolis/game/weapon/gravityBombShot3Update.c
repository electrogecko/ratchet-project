// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DBA78 D_001DBA7C

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x47
    /* 0x000 */ char pad[70];
    /* 0x046 */ unsigned char type;
} Model;

typedef struct { // 0x2548
    /* 0x000 */ char pad[9540];
    /* 0x2544 */ int id;
} Player;
typedef struct Moby Moby;

typedef struct { // 0x50
    /* 0x000 */ Vector velocity;
    /* 0x010 */ float spin[4];
    /* 0x020 */ Vector normal;
    /* 0x030 */ int flags;
    /* 0x034 */ int slot;
    /* 0x038 */ int net;
    /* 0x03c */ Moby *owner;
    /* 0x040 */ Player *player;
} Data;

struct Moby { // 0x100
    /* 0x000 */ char pad[16];
    /* 0x010 */ Vector pos;
    /* 0x020 */ unsigned char state;
    /* 0x021 */ char gap[3];
    /* 0x024 */ Model *model;
    /* 0x028 */ char gap1[12];
    /* 0x034 */ unsigned short flags;
    /* 0x036 */ char gap2[50];
    /* 0x068 */ Data *data;
    /* 0x06c */ char gap3[76];
    /* 0x0b8 */ int mode;
    /* 0x0bc */ char gap4[52];
    /* 0x0f0 */ Vector angle;
};

typedef struct { // 0x60
    /* 0x000 */ Vector normal;
    /* 0x010 */ Vector end;
    /* 0x020 */ Vector velocity;
    /* 0x030 */ Moby *hit;
    /* 0x034 */ int *ignored;
    /* 0x038 */ int count;
    /* 0x03c */ float radius;
    /* 0x040 */ float bounce;
    /* 0x044 */ float threshold;
    /* 0x048 */ int unused;
    /* 0x04c */ int mask;
    /* 0x050 */ int reflectType5;
    /* 0x054 */ int hotspot;
    /* 0x058 */ int extend;
    /* 0x05c */ float length;
} Shot;

typedef struct { // 0x14
    /* 0x000 */ char pad[16];
    /* 0x010 */ float size;
} Bounds;

typedef struct { // 0x2c
    /* 0x000 */ char pad[40];
    /* 0x028 */ Moby *effect;
} Event;

extern float D_001DBA78, D_001DBA7C;
extern Vector D_0025BA20[];
extern void effectMotionGetMovementAxisVector_Metropolis(float *, float *, int);
extern void mode8LifecycleNoop_Metropolis(int, float *, int);
extern void guiScaleResolvedVector_Metropolis(Player *, float *, float *, float);
extern int gravityBombResolveCollisionAndTargetState_Metropolis(Shot *, int);
extern Bounds *mobyGetPVarStateObject_Metropolis(Moby *);
extern void guiResolvePlayerRelativeVector_Metropolis(Player *, float *, float *);
extern void vecScale_Metropolis(float *, float *, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int vaCollLineFix_Metropolis(float *, float *, int, Moby *, void *);
extern void vaSoundMobyPlayFunc_Metropolis(int, int, Moby *);
extern Moby *gravityBombOClass1091Create_Metropolis(float *, float *, int, Player *);
extern int modeAllowsNetworkedGameplaySystems_Metropolis(void);
extern Event *vehicleWeaponNetEventFindByNetId_Metropolis(int);
extern void mode8ClearSlotState_Metropolis(int);
extern void vaMobyDeleteFunc_Metropolis(Moby *);
extern float angleAddWrapPi_Metropolis(float, float);
extern void mobyDefaultEffectTextureIfPending_Metropolis(Moby *, float);

void gravityBombShot3Update_Metropolis(Moby *m)
{
    Data *p = m->data;

    switch (m->state) {
    case 0:
        m->state = 1;
        /* Fall through to the first movement step. */
    case 1: {
        Vector start;
        int ignored[2];
        Vector axis;
        Shot shot;
        int result;
        Moby *hit;

        *(UyaQuadword *)start = *(UyaQuadword *)m->pos;
        effectMotionGetMovementAxisVector_Metropolis(start, axis, 1);
        storeLoadedSumXYZ(m->pos, m->pos, p->velocity);
        mode8LifecycleNoop_Metropolis(p->slot, p->velocity, 0);
        guiScaleResolvedVector_Metropolis(p->player, m->pos, p->velocity, .00555555569f);

        ignored[0] = 0;
        ignored[1] = 4223;
        *(UyaQuadword *)shot.normal = *(UyaQuadword *)start;
        *(UyaQuadword *)shot.end = *(UyaQuadword *)m->pos;
        *(UyaQuadword *)shot.velocity = *(UyaQuadword *)p->velocity;
        shot.hit = m;
        shot.ignored = ignored;
        shot.count = 2;
        shot.radius = .25f;
        shot.bounce = D_001DBA78;
        shot.threshold = D_001DBA7C;
        shot.unused = 0;
        shot.mask = 0;
        shot.extend = 0;
        result = gravityBombResolveCollisionAndTargetState_Metropolis(&shot, p->player->id);

        /* Ignore a hit on the owner by restoring the proposed motion. */
        if (shot.hit && shot.hit == p->owner) {
            *(UyaQuadword *)shot.normal = *(UyaQuadword *)start;
            *(UyaQuadword *)shot.end = *(UyaQuadword *)m->pos;
            *(UyaQuadword *)shot.velocity = *(UyaQuadword *)p->velocity;
            shot.hit = 0;
            shot.ignored = ignored;
            shot.count = 2;
            shot.radius = .25f;
            shot.bounce = D_001DBA78;
            shot.threshold = D_001DBA7C;
            shot.unused = 0;
            shot.mask = 0;
            shot.extend = 0;
        } else if (result == 2) {
            m->state = 2;
        }

        *(UyaQuadword *)m->pos = *(UyaQuadword *)shot.end;
        *(UyaQuadword *)p->velocity = *(UyaQuadword *)shot.velocity;
        *(UyaQuadword *)p->normal = *(UyaQuadword *)shot.normal;
        hit = shot.hit;
        if (hit && hit != p->owner &&
            (hit->model->type == 5 || hit->model->type == 9 || hit->flags & 0x4000)) {
            Bounds *bounds = mobyGetPVarStateObject_Metropolis(shot.hit);
            Vector from;
            Vector to;
            Vector offset;

            guiResolvePlayerRelativeVector_Metropolis(p->player, shot.hit->pos, to);
            *(UyaQuadword *)from = *(UyaQuadword *)m->pos;
            if (bounds) {
                vecScale_Metropolis(offset, to, bounds->size);
                storeLoadedSumXYZ(from, from, offset);
            }

            /* Probe back through the impact and use the latest contact normal. */
            vecScale_Metropolis(to, to, -3.f);
            m->state = 2;
            storeLoadedSumXYZ(to, to, from);
            *(UyaQuadword *)m->pos = *(UyaQuadword *)D_0025BA20[0];
            *(UyaQuadword *)p->normal = *(UyaQuadword *)D_0025BA20[2];
            vecNormalizeToLength_Metropolis(p->normal, p->normal, 1.f);
            if (vaCollLineFix_Metropolis(from, to, 6, shot.hit, 0)) {
                *(UyaQuadword *)m->pos = *(UyaQuadword *)D_0025BA20[0];
                *(UyaQuadword *)p->normal = *(UyaQuadword *)D_0025BA20[2];
                vecNormalizeToLength_Metropolis(p->normal, p->normal, 1.f);
            }
        }
        break;
    }

    case 2: {
        Moby *effect;

        vaSoundMobyPlayFunc_Metropolis(0, 0, m);
        effect = gravityBombOClass1091Create_Metropolis(m->pos, p->normal, p->net, p->player);
        if (modeAllowsNetworkedGameplaySystems_Metropolis() && effect) {
            Event *event = vehicleWeaponNetEventFindByNetId_Metropolis(p->net);
            if (event)
                event->effect = effect;
        }
        /* Retail assigns the mode unconditionally after event registration. */
        effect->mode = p->flags;
        mode8ClearSlotState_Metropolis(p->slot);
        vaMobyDeleteFunc_Metropolis(m);
        return;
    }
    }

    m->angle[0] = angleAddWrapPi_Metropolis(m->angle[0], p->spin[0]);
    m->angle[1] = angleAddWrapPi_Metropolis(m->angle[1], p->spin[1]);
    mobyDefaultEffectTextureIfPending_Metropolis(m, .2f);
    if (m->pos[0] < 2.f || m->pos[0] > 1021.f ||
        m->pos[1] < 2.f || m->pos[1] > 1021.f ||
        m->pos[2] < 2.f || m->pos[2] > 1021.f) {
        mode8ClearSlotState_Metropolis(p->slot);
        vaMobyDeleteFunc_Metropolis(m);
    }
}
