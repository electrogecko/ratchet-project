// shelf-compile-profile: g8_opt_stack_eeas_loop6_single_g1
// shelf-hoist-only: D_001DCD4C

#include "metropolis_magnitude.h"

typedef unsigned char u8;
typedef struct Moby Moby;

typedef struct {
    float health;
    short sign;
} Health;

typedef struct {
    Health *health;
    char pad[28];
    void *threshold;
    char gap[12];
    float hp;
    short spare, timer;
    char gap1[296];
    u8 pulse[8];
    char gap2[264];
    Moby *child;
    char gap3[44];
    Moby *attacker;
    char gap4[40];
    int dead;
    char gap5[32];
    int team;
} Actor;

struct Moby {
    char pad[104];
    Actor *actor;
    char gap[60];
    u8 hit, pad2;
    short type;
    char gap2[12];
    Moby *parent;
    char gap3[68];
};

typedef struct {
    char pad[16];
    u8 state, gap[51];
    int time;
    u8 anim, gap2[15];
    float factor;
    char gap3[20];
    short index;
    u8 pad2[5], blocked;
    char gap4[48];
    float scale;
} Control;

typedef struct {
    char pad[32];
    Moby *source;
    char gap[8];
    float amount;
} Damage;

typedef struct Guber Guber;
struct Guber {
    char pad[20];
    struct {
        char pad[28];
        int (*sameTeam)(Guber *, int);
    } *ops;
};

extern Moby *D_001DCD4C;
extern int D_002412AC;
extern void mobyUpdateColorPulse_Metropolis(Moby *);
extern void family2ObjectQueueReleasePacket_Metropolis(int);
extern Damage *vaMobyGetDamageFunc_Metropolis(Moby *, int, int);
extern Guber *vaGuberGetObjectByMoby_Metropolis(Moby *);
extern int vaFastDecTimeShort_Metropolis(short *);
extern void mobyStartColorPulse_Metropolis(Moby *, u8 *);
extern float mobyEffectQueryStateValue_Metropolis(Moby *, Damage *);
extern int family2MobyGetLocalStateLatch_Metropolis(Moby *);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern void mobyUpdateTimedThresholdBits_Metropolis(Moby *, void *, Health *);

int effect109fApplyDamageAndMotion_Metropolis(Moby *obj, Control *control, int uid, int unused, int local)
{
    Actor *p = obj->actor;
    Health *health = p->health;
    void *threshold = p->threshold;
    Damage *hit;
    float amount;
    int timeout;

    p->attacker = 0;
    mobyUpdateColorPulse_Metropolis(obj);
    if (p->hp <= 0.f)
        ++p->dead;
    if (p->dead > 200)
        family2ObjectQueueReleasePacket_Metropolis(uid);

    if (local)
        hit = vaMobyGetDamageFunc_Metropolis(obj, 1, 0);
    else
        hit = vaMobyGetDamageFunc_Metropolis(obj, 0x10000, 0);
    if (!hit) {
        if (local)
            hit = vaMobyGetDamageFunc_Metropolis(p->child, 1, 0);
        else
            hit = vaMobyGetDamageFunc_Metropolis(p->child, 0x10000, 0);
        if (hit)
            p->child->hit = 255;
    }

    if (hit) {
        Moby *source = hit->source;
        if (source && source->type == 6217 && source->actor &&
            *(int *)((u8 *)source->actor + 44) == p->team)
            hit = 0;
    }

    if (hit && hit->source) {
        Moby *root = hit->source;
        Guber *owner;
        while (root->parent)
            root = root->parent;
        owner = vaGuberGetObjectByMoby_Metropolis(root);
        if (owner && owner->ops->sameTeam(owner, p->team)) {
            hit = 0;
            obj->hit = 255;
        }
        if (hit)
            p->attacker = root;
    }

    vaFastDecTimeShort_Metropolis(&p->timer);
    if (hit && p->timer) {
        hit = 0;
        obj->hit = 255;
    }

    if (hit) {
        p->pulse[7] = 200;
        mobyStartColorPulse_Metropolis(obj, p->pulse);
        {
            float raw = hit->amount;
            if (control->scale != 0.f && hit->source && obj->type == hit->source->type)
                hit->amount = raw * control->scale;
        }
        p->timer = 10;
        if (hit->source && hit->source->type == 4239)
            p->timer = 60;
    }

    amount = mobyEffectQueryStateValue_Metropolis(obj, hit);
    obj->hit = 255;
    health->health -= amount;

    if (p->hp <= 0.f && family2MobyGetLocalStateLatch_Metropolis(obj))
        mobySetStateAndRememberPrevious_Metropolis(obj, control->state, control->anim);
    if (threshold)
        mobyUpdateTimedThresholdBits_Metropolis(obj, threshold, health);

    if (amount != 0.f) {
        control->index = -1;
        if (hit && hit->source)
            control->index = hit->source - D_001DCD4C;
        timeout = health->sign * control->factor <= 0.f ? 90 : 300;
        if (!control->blocked) {
            int elapsed = D_002412AC - control->time;
            register int expired __asm__("$2") = signedMagnitude(elapsed) > timeout;
            /* Retail computes this condition but returns zero either way. */
            __asm__ ("" : : "r"(expired));
        }
    }

    {
        register int result __asm__("$2") = 0;
        __asm__ ("" : "+r"(result));
        return result;
    }
}
