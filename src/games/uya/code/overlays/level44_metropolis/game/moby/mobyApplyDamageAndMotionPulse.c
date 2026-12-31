// shelf-compile-profile: g8_opt_stack_eeas_loop6_single_pulse_g1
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
    u8 state, gap[19];
    unsigned short flags;
    char gap2[50];
    Actor *actor;
    char gap3[41];
    u8 anim, tail[18];
    u8 hit, pad2;
    short type;
    char gap5[20];
    Vector axis;
    char pad6[48];
};

typedef struct {
    char pad[7];
    u8 alpha, gap0[8];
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
    int padding, mode, locked, delay;
} Control;

typedef struct {
    Vector unused, dir;
    Moby *source;
    char gap[4];
    u8 kind, pad[3];
    float amount;
    int flags;
} Damage;

extern Moby *D_001DCD4C;
extern int D_002412AC, D_001D5A1C;
extern void mobyUpdateColorPulse_Metropolis(Moby *, Control *);
extern void mobyColorPulseResetMaskState_Metropolis(Moby *, Control *);
extern Damage *vaMobyGetDamageFunc_Metropolis(Moby *, int, int);
extern int vaFastDecTimeShort_Metropolis(short *);
extern float mobyEffectQueryStateValue_Metropolis(Moby *, Damage *);
extern int mobyColorPulseMaskAllowsCurrentBit_Metropolis(Moby *, Control *);
extern void mobyUpdateTimedThresholdBits_Metropolis(Moby *, void *, Health *);
extern void vecScale_Metropolis(float *, float *, float);
extern int func_00480568(Moby *, Control *, float *, int, int);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern void vaFastDecTimeInt_Metropolis(int *);
extern void mobyAccumulatePlayerDamageMeter_Metropolis(Moby *, int, float);
extern void mobyUpdateEffectMotionAndDamagePulse_Metropolis(Moby *, Control *);
extern void mobyStartColorPulse_Metropolis(Moby *, Control *);

int mobyApplyDamageAndMotionPulse_Metropolis(Moby *obj, Control *control, int special, int local, int pause)
{
    Vector dir;
    int level = 0, timeout;
    int stun, apply;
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
    mobyColorPulseResetMaskState_Metropolis(obj, control);
    raw = 0.f;
    hit = vaMobyGetDamageFunc_Metropolis(obj, local ? 1 : 65536, 0);
    stun = 0;
    if (!vaFastDecTimeShort_Metropolis(&health->timer))
        hit = 0;
    vaFastDecTimeInt_Metropolis(&control->delay);

    if (hit) {
        register float baseDamage __asm__("$f2");

        if (hit->kind == 10)
            stun = 1;
        raw = hit->amount;
        baseDamage = raw;
        if (stun && obj->type == 6969 && health->hp <= 0.f)
            stun = 0;
        if (control->scale != 0.f && hit->source && obj->type == hit->source->type) {
            register float value __asm__("$f0") = baseDamage * control->scale;
            __asm__ ("" : "+f"(value));
            hit->amount = value;
        }
        if (special)
            hit->amount *= control->mult;
    }

    amount = mobyEffectQueryStateValue_Metropolis(obj, hit);
    obj->hit = 255;
    if (mobyColorPulseMaskAllowsCurrentBit_Metropolis(obj, control) || obj->pos.f[2] < control->floor) {
        amount = health->hp;
        hit = 0;
    }
    if (!stun)
        health->hp -= amount;
    if (threshold)
        mobyUpdateTimedThresholdBits_Metropolis(obj, threshold, health);
    if (amount == 0.f)
        return 0;

    mobyAccumulatePlayerDamageMeter_Metropolis(obj, health->id, amount);
    control->index = -1;
    if (hit && hit->source)
        control->index = hit->source - D_001DCD4C;

    scaled = health->sign * control->factor;
    timeout = scaled <= 0.f ? 90 : 300;
    if (!control->blocked && signedMagnitude(D_002412AC - control->time) > timeout) {
        if (amount < scaled)
            amount = scaled;
    }

    if (stun) {
        level = 3;
    } else {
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

        if (health->hp <= 0.f && obj->type == 6619)
            level = 5;
        if (hit && hit->source && hit->source->type == 6211 && !control->locked)
            level = health->hp <= 0.f ? 4 : 2;
        if (special && (unsigned)(level - 1) < 3)
            level = 6;
    }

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

    apply = 1;
    if ((control->mode & 1) && (control->state == 255 || obj->state == control->state) &&
        (control->anim == 255 || obj->anim == control->anim) && level != 4)
        apply = 0;

    if ((!control->delay && !pause) || health->hp <= 0.f) {
        if (apply) {
            if (func_00480568(obj, control, dir.f, level, -1)) {
                /* GP alias of the D_002412AC time word. */
                control->time = D_001D5A1C;
                if (control->anim != 255 && control->anim)
                    mobySetStateAndRememberPrevious_Metropolis(obj, control->state, control->anim);
                else if (control->state != 255 && control->state)
                    mobySetStateAndRememberPrevious_Metropolis(obj, control->state, -1);
                control->timer = 0;
                mobyUpdateEffectMotionAndDamagePulse_Metropolis(obj, control);
            }
            return level;
        }
    }

    control->alpha = 255;
    mobyStartColorPulse_Metropolis(obj, control);
    return level;
}
