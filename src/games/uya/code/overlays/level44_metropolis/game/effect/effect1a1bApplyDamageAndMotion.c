// shelf-compile-profile: g8_opt_stack_eeas_loop6_single_g1
// shelf-hoist-only: D_001DCD4C

#include "metropolis_magnitude.h"

typedef unsigned char u8;
typedef struct Moby Moby;

typedef struct {
    float health;
    short sign, timer;
} Health;

typedef struct {
    Health *health;
    char pad[28];
    void *threshold;
    char gap[12];
    float hp;
    char gap1[252];
    u8 pulse[8];
    char gap2[428];
    int dead;
} Actor;

struct Moby {
    char pad[32];
    u8 state, extra[33], previous, anim, extra2[28], flags, extra3[7];
    Actor *actor;
    char gap[36];
    u8 *teamData;
    char tail[20];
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

typedef struct {
    int pad;
    Guber *(*getOwner)(Moby *);
} Functions;

extern Moby *D_001DCD4C;
extern int D_002412AC;
extern void mobyUpdateColorPulse_Metropolis(Moby *);
extern void family2ObjectQueueReleasePacket_Metropolis(int);
extern Damage *vaMobyGetDamageFunc_Metropolis(Moby *, int, int);
extern Functions *vaGetMobyFunctions_Metropolis(Moby *);
extern int vaFastDecTimeShort_Metropolis(short *);
extern void mobyStartColorPulse_Metropolis(Moby *, u8 *);
extern float mobyEffectQueryStateValue_Metropolis(Moby *, Damage *);
extern int family2MobyGetLocalStateLatch_Metropolis(Moby *);
extern void mobyAnimBlendToSequence_Metropolis(Moby *, int, int, int);
extern void mobyUpdateTimedThresholdBits_Metropolis(Moby *, void *, Health *);

int effect1a1bApplyDamageAndMotion_Metropolis(Moby *obj, Control *control, int uid, int unused, int local)
{
    Actor *p = obj->actor;
    u8 *teamData = obj->teamData;
    Health *health = p->health;
    void *threshold = p->threshold;
    Damage *hit;
    float amount;
    int timeout;

    mobyUpdateColorPulse_Metropolis(obj);
    if (p->hp <= 0.f)
        ++p->dead;
    if (p->dead > 200)
        family2ObjectQueueReleasePacket_Metropolis(uid);

    if (local)
        hit = vaMobyGetDamageFunc_Metropolis(obj, 1, 0);
    else
        hit = vaMobyGetDamageFunc_Metropolis(obj, 0x10000, 0);
    if (!vaFastDecTimeShort_Metropolis(&health->timer))
        hit = 0;

    if (hit && hit->source && teamData) {
        Moby *root = hit->source;
        Guber *owner;
        while (root->parent)
            root = root->parent;
        owner = vaGetMobyFunctions_Metropolis(root)->getOwner(root);
        if (owner && owner->ops->sameTeam(owner, *(int *)(teamData + 24))) {
            hit = 0;
            obj->hit = 255;
        }
    }

    if (hit) {
        p->pulse[7] = 128;
        mobyStartColorPulse_Metropolis(obj, p->pulse);
        {
            float raw = hit->amount;
            if (control->scale != 0.f && hit->source && obj->type == hit->source->type)
                hit->amount = raw * control->scale;
        }
    }

    amount = mobyEffectQueryStateValue_Metropolis(obj, hit);
    obj->hit = 255;
    health->health -= amount;

    if (p->hp <= 0.f && family2MobyGetLocalStateLatch_Metropolis(obj) && obj->state != control->state)
        family2ObjectQueueReleasePacket_Metropolis(uid);
    else if (hit && amount > p->hp * .01f && obj->anim != 4)
        mobyAnimBlendToSequence_Metropolis(obj, 4, 0, 10);
    if (threshold)
        mobyUpdateTimedThresholdBits_Metropolis(obj, threshold, health);

    if (amount == 0.f) {
        if ((obj->previous == 4 || obj->anim == 4) && (obj->flags & 2)) {
            if (obj->state == 4) {
                if (obj->anim != 3) {
                    mobyAnimBlendToSequence_Metropolis(obj, 3, 0, 10);
                    return 0;
                }
            } else if (obj->anim != 2) {
                mobyAnimBlendToSequence_Metropolis(obj, 2, 0, 10);
            }
        }
    } else {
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
