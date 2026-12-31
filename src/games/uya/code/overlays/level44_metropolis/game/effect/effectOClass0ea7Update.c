// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct Moby Moby;
typedef struct {
    Vector velocity;
    Moby *owner;
    float damage;
    u8 pad[8];
    float size;
    int timer, pad2, source;
    unsigned event;
    u8 active, pad3[3];
    float minSpeed, maxSpeed;
} Shot;
struct Moby {
    char pad[16];
    Vector pos;
    u8 state, gap[71];
    Shot *shot;
    char pad1[62];
    unsigned short oclass;
    char pad2[20];
    Vector axis[3];
};
typedef struct {
    char pad[20];
    int flags;
    u8 a, b;
    unsigned short oclass;
    char gap[12];
    unsigned event;
    int unused;
} Contact;
extern struct { char pad[9544]; int team; } *D_0024949C;
extern struct { char pad[24]; Moby *hit; char gap[4]; Vector point; } D_0025BA00;
extern void effectOClass0ea7DrawCallback_Metropolis(Moby *);
extern void effectSpawnLinkedStateObject_Metropolis(Contact *, Moby *, int, float *, float);
extern void mode8RestoreTeamMobyTargets_Metropolis(int);
extern int vaCollLineFix_Metropolis(float *, float *, int, Moby *, Contact *);
extern void mode8ClearTeamMobyTargets_Metropolis(void);
extern void vecScale_Metropolis(float *, float *, float);
extern int vaCollMobysSphereFix_Metropolis(float, float *, int, Moby *, Contact *);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern void effectOClass0ea7EmitStateBurst_Metropolis(float *, float, int, int, int, int, int);
extern void vaMobyDeleteFunc_Metropolis(Moby *);
extern void vecRotateAroundAxis_Metropolis(float *, float *, float *, float);
extern void vaRegisterDrawFunction_Metropolis(void (*)(Moby *), Moby *);

void effectOClass0ea7Update_Metropolis(Moby *moby)
{
    Shot *p = moby->shot;
    Moby *ignore = p->event == 0xffffffff ? moby : p->owner;

    if (++p->timer > 68) {
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }

    switch (moby->state) {
    case 0: {
        Vector next;
        Contact contact;
        Vector v;
        Contact c;
        int hit;
        Contact *impact;
        float *pos = moby->pos;

        p->minSpeed += p->maxSpeed;
        {
            UyaQuadword v0, value;
            /* Read the velocity after the speed update. */
            __asm__ ("lqc2 %0,%1" : "=j"(v0) : "m"(*(UyaQuadword *)p->velocity), "m"(p->minSpeed));
            value = loadVector(pos);
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(value) : "j"(v0));
            storeVector(next, value);
        }

        effectSpawnLinkedStateObject_Metropolis(&contact, moby, p->source, p->velocity, p->damage);
        contact.oclass = moby->oclass;
        contact.event = p->event;
        contact.a = 0;
        contact.b = 1;
        mode8RestoreTeamMobyTargets_Metropolis(D_0024949C ? D_0024949C->team : -1);
        hit = vaCollLineFix_Metropolis(pos, next, 0, ignore, &contact);
        mode8ClearTeamMobyTargets_Metropolis();

        if (hit) {
            register float *center __asm__("$4");
            Moby *excluded;
            float radius;
            register int mask __asm__("$5");

            if (D_0025BA00.hit) {
                float *point;
                if (D_0025BA00.hit == p->owner)
                    goto advance;
                *(UyaQuadword *)v = *(UyaQuadword *)p->velocity;
                vecScale_Metropolis(v, v, 2.0f);
                point = D_0025BA00.point;
                impact = &c;
                v[3] = 5627.925f;
                effectSpawnLinkedStateObject_Metropolis(impact, moby, p->source, v, p->damage);
                c.b = 1;
                c.oclass = moby->oclass;
                c.flags = 0x10001;
                c.a = 0;
                c.event = p->event;
                mode8RestoreTeamMobyTargets_Metropolis(D_0024949C ? D_0024949C->team : -1);
                radius = 1.0f;
                /* Set the radius before passing the contact point. */
                __asm__ ("" : "+r"(point) : "f"(radius));
                center = point;
                mask = 0;
                excluded = moby;
            } else {
                float *point;
                *(UyaQuadword *)v = *(UyaQuadword *)p->velocity;
                vecScale_Metropolis(v, v, 3.0f);
                point = D_0025BA00.point;
                impact = &c;
                v[3] = 5627.925f;
                effectSpawnLinkedStateObject_Metropolis(impact, moby, p->source, v, p->damage);
                c.b = 1;
                c.oclass = moby->oclass;
                c.a = 0;
                c.event = p->event;
                mode8RestoreTeamMobyTargets_Metropolis(D_0024949C ? D_0024949C->team : -1);
                radius = 2.0f;
                center = point;
                excluded = ignore;
                mask = 0;
            }
            vaCollMobysSphereFix_Metropolis(radius, center, mask, excluded, impact);
            mode8ClearTeamMobyTargets_Metropolis();
            mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
            return;
        }

advance:
        {
            *(UyaQuadword *)moby->pos = *(UyaQuadword *)next;
            vecScale_Metropolis(v, p->velocity, -0.5f);
            clearQuadword(&c);
        }
        break;
    }
    case 1:
        effectOClass0ea7EmitStateBurst_Metropolis(moby->pos, 5.85f,
             0x803b0612, 0x80da5615, 0x64ffffff, 0x507030ff, 0x320000ff);
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }

    vecRotateAroundAxis_Metropolis(moby->axis[2], moby->axis[2], moby->axis[1], 0.0f);
    vecRotateAroundAxis_Metropolis(moby->axis[0], moby->axis[0], moby->axis[1], 0.0f);
    vaRegisterDrawFunction_Metropolis(effectOClass0ea7DrawCallback_Metropolis, moby);
}
