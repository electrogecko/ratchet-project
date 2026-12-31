// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    Vector direction, origin, target;
    u8 pad[9], variant, slot, sent;
    u8 *player;
    short aimed;
    u8 pad2[10];
    u8 *victim;
    float distance;
} Shot;

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 pad1[72];
    Shot *shot;
    u8 pad2[62];
    unsigned short type;
} Moby;

typedef struct {
    Vector direction;
    Moby *owner;
    int flags;
    u8 first, second;
    unsigned short type;
    float damage;
    int count;
} Hit;

typedef struct {
    u8 pad[33];
    signed char upgrade;
    u8 pad2[14];
    float damage;
    u8 pad3[76];
} Weapon;

typedef struct {
    u8 pad[24];
    u8 *hit;
} Collision;

extern Weapon D_003BA090[];
extern Collision D_0025BA00[];
extern float D_0025BA20[];
extern int playerHasWeaponUpgradeBit_Metropolis(u8 *, int);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void mode8RestoreTeamMobyTargets_Metropolis(int);
extern int vaCollLineFix_Metropolis(float *, float *, int, int, Hit *);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern int pVarStateObjectHasActiveLink_Metropolis(u8 *);
extern u8 *vaGuberGetObjectByMoby_Metropolis(u8 *);
extern void fluxRifleShotSendImpactPacket_Metropolis(Moby *, u8 *);
extern void mobyColorPulseQueuePush_Metropolis(u8 *, Moby *, int, float *, Hit *, float);
extern void fluxRifleShotEmitImpactEffects_Metropolis(Moby *, float *);
extern void mode8ClearTeamMobyTargets_Metropolis(void);
extern void vaSoundMobyPlayFunc_Metropolis(int, int, Moby *);

static inline Weapon *weapon(u8 *player)
{
    Weapon *w;

    if (playerHasWeaponUpgradeBit_Metropolis(player, 3))
        w = &D_003BA090[D_003BA090[3].upgrade];
    else {
        w = D_003BA090;
        __asm__ ("" : "+r"(w));
        w += 3;
    }
    return w;
}

static inline u8 *linked(u8 *obj)
{
    u8 *g = vaGuberGetObjectByMoby_Metropolis(obj);
    u8 *result = 0;

    if (g) {
        if (!(g[3] & 15))
            result = g;
    }
    return result;
}

int fluxRifleShotCheckImpact_Metropolis(Moby *obj, float *start)
{
    Shot *p = obj->shot;
    Hit h;
    Vector end, delta, impact;
    int hit, active;

    h.flags = 0x10001;
    h.owner = obj;
    h.damage = weapon(p->player)->damage;
    h.count = 1;
    *(UyaQuadword *)h.direction = *(UyaQuadword *)p->direction;
    vecNormalizeToLength_Metropolis(h.direction, h.direction, 1.0f);
    h.first = 1;
    h.second = 1;
    h.type = obj->type;
    h.direction[3] = 5627.9248f;
    *(UyaQuadword *)end = *(UyaQuadword *)obj->pos;

    mode8RestoreTeamMobyTargets_Metropolis(*(int *)(p->player + 9544));
    hit = vaCollLineFix_Metropolis(start, end, 0, *(int *)(p->player + 9508),
                                   p->variant ? &h : 0);

    if (!hit && p->aimed && vecDistanceSquared_Metropolis(p->origin, end) > p->distance) {
        *(UyaQuadword *)D_0025BA20 = *(UyaQuadword *)p->target;
        /* The hit object field precedes the contact vector by eight bytes. */
        *(u8 **)((unsigned)D_0025BA20 - 8) = 0;
        hit = 1;
    }

    if (hit) {
        register Collision *collision __asm__("$16");
        register unsigned high __asm__("$16");
        register unsigned saved __asm__("$20");
        register float *point __asm__("$2");
        UyaQuadword pos, step;
        u8 *target = D_0025BA00->hit;

        if (target && target != p->victim && !p->player[6676] &&
            !pVarStateObjectHasActiveLink_Metropolis(target)) {
            if (p->victim || linked(D_0025BA00->hit))
                goto miss;
        }

        {
            register UyaQuadword dest __asm__("vf1");
            register UyaQuadword src __asm__("vf2");
            __asm__ volatile ("lqc2 %0,%2\n\tlqc2 %1,%3"
                     : "=j"(dest), "=j"(src)
                     : "m"(*(UyaQuadword *)end), "m"(*(UyaQuadword *)start));
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(src) : "j"(dest));
            storeVector(delta, src);
        }
        vecNormalizeToLength_Metropolis(delta, delta, .25f);

        /* Keep the contact address split across both VU0 loads. The effect
         * point and the shot center lie on opposite sides of the contact. */
        __asm__ ("lui %0,%%hi(%1)" : "=r"(high) : "i"(D_0025BA20));
        __asm__ volatile ("lqc2 %0,%2\n\tlqc2 %1,%%lo(%3)(%4)"
                 : "=j"(step), "=j"(pos)
                 : "m"(*(UyaQuadword *)delta), "i"(D_0025BA20), "r"(high) : "memory");
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(step) : "j"(pos));
        storeVector(impact, step);
        saved = high;
        __asm__ ("" : "+r"(saved));

        vecNormalizeToLength_Metropolis(delta, delta, -.5f);
        __asm__ ("lqc2 %1,%%lo(%3)(%4)\n\tlqc2 %0,%2"
                 : "=j"(step), "=j"(pos)
                 : "m"(*(UyaQuadword *)delta), "i"(D_0025BA20), "r"(high) : "memory");
        __asm__ ("addiu %0,%1,%%lo(%2)" : "=r"(point) : "r"(high), "i"(D_0025BA20));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(step) : "j"(pos));
        collision = (Collision *)((unsigned)point - 32);
        storeVector(obj->pos, step);

        active = linked(collision->hit) != 0;
        if (p->player && p->player[6676] && p->variant && !p->sent)
            fluxRifleShotSendImpactPacket_Metropolis(obj, collision->hit);
        if (!p->victim && !p->player[6676] && (collision = D_0025BA00)->hit) {
            float damage = weapon(p->player)->damage;
            float *contact;
            __asm__ ("addiu %0,%1,%%lo(%2)" : "=r"(contact) : "r"(saved), "i"(D_0025BA20));
            mobyColorPulseQueuePush_Metropolis(collision->hit, obj, 0x10001,
                                              contact, &h, damage);
        }

        fluxRifleShotEmitImpactEffects_Metropolis(obj, impact);
        mode8ClearTeamMobyTargets_Metropolis();
        if (!active)
            vaSoundMobyPlayFunc_Metropolis(0, 0, obj);
        return 1;
    }

miss:
    mode8ClearTeamMobyTargets_Metropolis();
    return 0;
}
