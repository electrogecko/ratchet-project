// shelf-compile-profile: g8_opt_stack_eeas_loop6_single_g1
// shelf-hoist-only: D_001DCD4C D_001D5A1C

#include "metropolis_quadword.h"
#include "metropolis_magnitude.h"

typedef unsigned char u8;
typedef union { float f[4]; UyaQuadword q; } Vector;
typedef struct Moby Moby;

typedef struct {
    float hp;
    short sign, timer;
    u8 gap[15], id, pad[4];
    short status;
} Health;

typedef struct {
    Health *health;
    char pad[28];
    void *threshold;
} Actor;

struct Moby {
    char pad[16];
    Vector pos;
    char gap[20];
    unsigned short flags;
    char gap2[50];
    Actor *actor;
    char gap3[36];
    u8 *teamData;
    u8 gap4, anim, tail[18];
    u8 hit, pad2;
    short type;
    char gap5[12];
    Moby *parent;
    int unused;
    Vector axis;
    char pad6[48];
};

typedef struct {
    char pad[16];
    u8 state, gap[9], timer, pad1[29];
    unsigned short flags;
    u8 extra[6];
    float floor;
    int time;
    u8 anim, gap2[15];
    float factor, high;
    char gap3[16];
    short index;
    u8 pad2[3], lock, pad3, blocked;
    char gap4[48];
    float scale, mult;
} Control;

typedef struct {
    Vector unused, dir;
    Moby *source;
    char gap[8];
    float amount;
    int flags;
} Damage;

typedef struct Guber Guber;
struct Guber {
    char pad[20];
    struct {
        char pad[28];
        int (*sameTeam)(Guber *, int);
    } *ops;
};

typedef struct {
    int pad;
    Guber *(*getOwner)(Moby *);
} Functions;

extern Moby *D_001DCD4C;
extern int D_002412AC, D_001D5A1C;
extern Moby *D_00248780[2];
extern int D_00290678[][156];
extern void mobyUpdateColorPulse_Metropolis(Moby *, Control *);
extern void mobyColorPulseResetMaskState_Metropolis(Moby *, Control *);
extern Damage *vaMobyGetDamageFunc_Metropolis(Moby *, int, int);
extern int vaFastDecTimeShort_Metropolis(short *);
extern Functions *vaGetMobyFunctions_Metropolis(Moby *);
extern float mobyEffectQueryStateValue_Metropolis(Moby *, Damage *);
extern int mobyColorPulseMaskAllowsCurrentBit_Metropolis(Moby *, Control *);
extern void mobyUpdateTimedThresholdBits_Metropolis(Moby *, void *, Health *);
extern void vecScale_Metropolis(float *, float *, float);
extern int func_00480568(Moby *, Control *, float *, int, int);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern void family2ObjectNoopMaintenance_Metropolis(void);

int family2ActorUpdateDamagePulseState_Metropolis(Moby *obj, Control *control, int special)
{
    Vector dir;
    int level = 0, i, timeout;
    u8 *team = obj->teamData;
    Actor *p;
    Health *health;
    void *threshold;
    Damage *hit;
    float raw, amount, scaled;

    if (!(obj->flags & 32))
        return 0;
    p = obj->actor;
    health = p->health;
    threshold = p->threshold;
    if (!control || !health)
        return 0;

    mobyUpdateColorPulse_Metropolis(obj, control);
    raw = 0.f;
    mobyColorPulseResetMaskState_Metropolis(obj, control);
    hit = vaMobyGetDamageFunc_Metropolis(obj, 65536, 0);
    if (!vaFastDecTimeShort_Metropolis(&health->timer))
        hit = 0;

    if (hit && hit->source && team) {
        Moby *root = hit->source;
        Guber *owner;
        while (root->parent)
            root = root->parent;
        owner = vaGetMobyFunctions_Metropolis(root)->getOwner(root);
        if (owner && owner->ops->sameTeam(owner, *(int *)(team + 24))) {
            hit = 0;
            obj->hit = 255;
        }
    }

    if (hit) {
        raw = hit->amount;
        if (control->scale != 0.f && hit->source && obj->type == hit->source->type)
            hit->amount = raw * control->scale;
        if (special)
            hit->amount *= control->mult;
    }

    if (health->status == 8)
        health->status = 10;
    amount = mobyEffectQueryStateValue_Metropolis(obj, hit);
    obj->hit = 255;

    if (mobyColorPulseMaskAllowsCurrentBit_Metropolis(obj, control) || obj->pos.f[2] < control->floor) {
        amount = health->hp;
        hit = 0;
    }
    health->hp -= amount;
    if (threshold)
        mobyUpdateTimedThresholdBits_Metropolis(obj, threshold, health);
    if (amount == 0.f)
        return 0;

    for (i = 0; i < 2; i++) {
        if (D_00248780[i] == obj)
            D_00290678[i][health->id] += (int)(amount * 32.f);
    }

    control->index = -1;
    if (hit && hit->source)
        control->index = hit->source - D_001DCD4C;

    scaled = health->sign * control->factor;
    timeout = scaled <= 0.f ? 90 : 300;
    if (!control->blocked && signedMagnitude(D_002412AC - control->time) > timeout) {
        if (amount < scaled)
            amount = scaled;
    }

    if (health->hp <= 0.f)
        level = 4;
    else if (amount >= health->sign * control->high)
        level = 3;
    else if (amount >= health->sign * control->factor)
        level = 2;
    else if (amount != 0.f && !control->blocked && hit && hit->source && hit->source->type == 71)
        level = 2;
    else if (raw != 0.f)
        level = 1;

    if (special && (unsigned)(level - 1) < 3)
        level = 6;
    if (!level || (control->flags & 3))
        return 0;
    if (obj->anim == control->anim && level < 4) {
        if (control->lock)
            return 0;
        if (control->timer < 2)
            return 0;
    }

    if (hit && (hit->flags & 1))
        dir.q = hit->dir.q;
    else {
        vecScale_Metropolis(dir.f, obj->axis.f, -1.f);
        dir.f[2] = 1.f;
        dir.f[3] = 5627.9248046875f;
    }

    if (func_00480568(obj, control, dir.f, level, -1)) {
        /* The GP load aliases the absolute time word D_002412AC. */
        control->time = D_001D5A1C;
        if (control->anim != 255 && control->anim)
            mobySetStateAndRememberPrevious_Metropolis(obj, control->state, control->anim);
        else if (control->state != 255 && control->state)
            mobySetStateAndRememberPrevious_Metropolis(obj, control->state, -1);
        control->timer = 0;
    }

    family2ObjectNoopMaintenance_Metropolis();
    return level;
}
