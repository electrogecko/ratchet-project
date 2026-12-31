// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D5A10 D_001DB23C D_001DB238 D_001DB240

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct Moby Moby;
typedef struct {
    char pad[16];
    Vector target, pos;
    Moby *owner;
    int timer;
    float speed, yawRate, pitchRate, strength;
    char gap[20];
    float damage;
    int event;
} Shot;
typedef struct {
    char pad[36];
    float scale;
} Class;
struct Moby {
    char pad[16];
    Vector pos;
    int state;
    Class *cls;
    int unused;
    float scale;
    u8 alpha, draw;
    char gap[54];
    Shot *shot;
    char skip[62];
    short oclass;
    char tail[68];
    Vector angles;
};
typedef struct {
    Vector velocity;
    Moby *source;
    int flags;
    u8 a, b;
    short oclass;
    float damage;
    int active, unused, event, pad;
} Contact;
typedef struct {
    char pad[24];
    Moby *hit;
    int value;
    Vector point, unused, normal;
} Hit;
extern struct { char pad[9544]; int team; } *D_0024949C;
extern Hit D_0025BA00;
extern Vector D_0025BA20[];
extern int *D_001D5A10;
extern int D_002412AC;
extern float D_001DB23C, D_001DB238, D_001DB240;
extern void vehicleWeaponShot15a5DrawCallback_Metropolis(Moby *);
extern void vaRegisterDrawFunction_Metropolis(void (*)(Moby *), Moby *);
extern float vaFastArcTan_Metropolis(float, float);
extern float mobyAngleSpringDamper_Metropolis(float, float, float *, float, float, float);
extern float vecLength3_Metropolis(float *);
extern float vecLength_Metropolis(float *);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern void vehicleWeaponShot15a5EmitSpawnParticles_Metropolis(Moby *, float *);
extern void vecNormalize3ToLength_Metropolis(float *, float *, float);
extern void mode8RestoreTeamMobyTargets_Metropolis(int);
extern int vaCollLineFix_Metropolis(float *, float *, int, Moby *, Contact *);
extern void mode8ClearTeamMobyTargets_Metropolis(void);
extern void vecReflectAcrossNormalIfIncoming_Metropolis(float *, float *, float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vehicleWeaponShot15a5EmitImpactBurst_Metropolis(Moby *, float *, float *, float, float);
extern void vaMobyDeleteFunc_Metropolis(Moby *);
extern int vaFastDecTimeInt_Metropolis(int *);

void vehicleWeaponShot15a5UpdateVisuals_Metropolis(Moby *moby)
{
    Shot *p;
    Vector old, velocity, delta;
    Contact contact;
    Vector buffer;
    register float *reflected __asm__("$19");
    int hit;
    float *point;

    if (!moby)
        return;
    p = moby->shot;
    if (!p)
        return;

    moby->scale += (moby->cls->scale - moby->scale) * 0.05f;
    p->speed += (1.f - p->speed) * 0.1f;
    vaRegisterDrawFunction_Metropolis(vehicleWeaponShot15a5DrawCallback_Metropolis, moby);

    storeLoadedDifferenceXYZ(delta, p->target, moby->pos);
    moby->angles[2] = mobyAngleSpringDamper_Metropolis(
        moby->angles[2], vaFastArcTan_Metropolis(delta[0], delta[1]),
        &p->yawRate, D_001DB23C, D_001DB238, D_001DB240);
    moby->angles[1] = mobyAngleSpringDamper_Metropolis(
        moby->angles[1], -vaFastArcTan_Metropolis(vecLength3_Metropolis(delta), delta[2]),
        &p->pitchRate, D_001DB23C, D_001DB238, D_001DB240);

    storeLoadedDifferenceXYZ(delta, p->target, p->pos);
    if (vecLength_Metropolis(delta) < 6.f)
        p->strength *= vecLength_Metropolis(delta) / 6.f;
    else
        p->strength += 0.1f;

    vecFromSphericalAngles_Metropolis(velocity, p->speed, moby->angles[2], -moby->angles[1]);
    if (moby->draw && (*D_001D5A10 < 3 || (D_002412AC & 1)))
        vehicleWeaponShot15a5EmitSpawnParticles_Metropolis(moby, velocity);

    point = moby->pos;
    *(UyaQuadword *)old = *(UyaQuadword *)moby->pos;
    {
        UyaQuadword v, q;
        /* Keep the two VU0 loads together after saving the previous point. */
        __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3" : "=j"(v), "=j"(q) : "m"(*(UyaQuadword *)p->pos), "m"(*(UyaQuadword *)velocity));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(v) : "j"(q));
        storeVector(p->pos, v);
    }
    *(UyaQuadword *)moby->pos = *(UyaQuadword *)p->pos;
    if (moby->pos[0] < 0 || moby->pos[1] < 0 || moby->pos[2] < 0) {
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }

    contact.source = moby;
    contact.flags = 0x1030001;
    contact.damage = p->damage;
    contact.active = 1;
    *(UyaQuadword *)contact.velocity = *(UyaQuadword *)velocity;
    vecNormalize3ToLength_Metropolis(contact.velocity, contact.velocity, 1.f);
    contact.velocity[2] = 1.f;
    contact.velocity[3] = 5627.925f;
    contact.a = 3;
    contact.b = 3;
    contact.oclass = moby->oclass;
    contact.event = p->event;
    {
        Moby *ignore = p->owner;
        mode8RestoreTeamMobyTargets_Metropolis(D_0024949C ? D_0024949C->team : -1);
        hit = vaCollLineFix_Metropolis(old, point, 0, ignore, &contact);
        mode8ClearTeamMobyTargets_Metropolis();
    }

    if (hit && ((D_0025BA00.hit && D_0025BA00.hit != p->owner
                && D_0025BA00.hit->oclass != 5541) || D_0025BA00.value > 0)) {
        float radius;
        Moby *other;
        *(UyaQuadword *)moby->pos = *(UyaQuadword *)D_0025BA20;
        vecFromSphericalAngles_Metropolis(velocity, p->speed, moby->angles[2], -moby->angles[1]);
        reflected = buffer;
        vecReflectAcrossNormalIfIncoming_Metropolis(reflected, velocity, D_0025BA20[2]);
        vecNormalizeToLength_Metropolis(reflected, reflected, 0.033333335f);
        /* The point symbol is 32 bytes into the line hit record. */
        other = ((Hit *)((char *)D_0025BA20 - 32))->hit;
        if (other && other != p->owner && other->oclass != 5541)
            radius = 2.5f;
        else
            radius = 1.5f;
        vehicleWeaponShot15a5EmitImpactBurst_Metropolis(p->owner, reflected, point, radius, p->damage);
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }

    if (vaFastDecTimeInt_Metropolis(&p->timer))
        vaMobyDeleteFunc_Metropolis(moby);
}
