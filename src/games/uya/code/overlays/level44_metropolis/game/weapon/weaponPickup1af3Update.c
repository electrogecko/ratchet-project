// shelf-compile-profile: g16_opt_stack_vu0_orbit_eeas_loop6_g1

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct Moby Moby;

typedef struct { // 0x10
    /* 0x00 */ char pad[8];
    /* 0x08 */ float radius;
    /* 0x0c */ float phase;
} Orbit;

typedef struct { // 0x30
    /* 0x00 */ char pad[32];
    /* 0x20 */ Orbit orbit;
} Part;

typedef struct { // 0x60
    /* 0x00 */ float bob;
    /* 0x04 */ float phase;
    /* 0x08 */ short timer;
    /* 0x0c */ float time;
    /* 0x10 */ Vector origin;
    /* 0x20 */ Vector axis;
    /* 0x30 */ Part *parts[4];
    /* 0x40 */ char pad[2];
    /* 0x42 */ unsigned char flags;
    /* 0x43 */ unsigned char extra;
    /* 0x44 */ short life[4];
    /* 0x4c */ char gap[4];
    /* 0x50 */ float seed[4];
} Pickup;

struct Moby { // 0x100
    /* 0x00 */ char pad[16];
    /* 0x10 */ Vector pos;
    /* 0x20 */ unsigned char state;
    /* 0x21 */ unsigned char gap[15];
    /* 0x30 */ unsigned char opacity;
    /* 0x31 */ unsigned char more[3];
    /* 0x34 */ unsigned short flags;
    /* 0x36 */ char unused[50];
    /* 0x68 */ Pickup *pickup;
    /* 0x6c */ char skip[44];
    /* 0x98 */ int link;
    /* 0x9c */ char space[28];
    /* 0xb8 */ Moby *owner;
    /* 0xbc */ unsigned char mode;
    /* 0xbd */ unsigned char tail[3];
    /* 0xc0 */ Vector right;
    /* 0xd0 */ Vector up;
    /* 0xe0 */ Vector forward;
    /* 0xf0 */ Vector angles;
};

extern Moby *D_00249780;
/* Reload the diagonal address for the cross product. */
extern Vector diagonal __asm__("D_002497C0");
extern Vector D_00249790, D_002497A0, D_002497B0, D_002497C0, D_002497D0, D_002497E0, D_002497F0, D_00249800;
extern float D_00246B10[4], D_0024A040[];
extern void weaponPickup1af3InitEffectTex_Metropolis(Moby *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern int randomIntMod_Metropolis(int);
extern void matrixFromEuler3x3_Metropolis(float *, float *);
extern void vecCross_Metropolis(float *, float *, float *);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern float randomSignedFloatRange_Metropolis(float, float);
extern void effectMotionOffsetAlongAxis_Metropolis(float *, float *, float *, float);
extern float vaFastSinf_Metropolis(float);
extern float angleAddWrapPi_Metropolis(float, float);
extern void weaponPickup1af3RefreshGlobalOrbitVectors_Metropolis(void);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, int, float);
extern void queueDeferredCallback_Metropolis(void (*)(Moby *), Moby *);
extern float vecDistance3_Metropolis(float *, float *);
extern void weaponPickup1af3BuildPartAnchorPosition_Metropolis(Moby *, float *, int);
extern void func_003D0170(Moby *, float *, int);
extern void weaponPickup1af3UpdateAttachedToPlayer_Metropolis(Moby *);

void weaponPickup1af3Update_Metropolis(Moby *moby)
{
    register Pickup *p __asm__("$19") = moby->pickup;
    Vector probe, anchor;
    int i, n;

    switch (moby->state) {
    case 0: {
        Moby *owner;
        float azimuth, elevation;
        int j, k;

        moby->state = 1;
        moby->flags |= 0x41;
        moby->link = 0;
        owner = moby->owner;
        moby->mode = 0;

        *(UyaQuadword *)moby->pos = *(UyaQuadword *)owner->pos;
        *(UyaQuadword *)moby->angles = *(UyaQuadword *)owner->angles;

        vecNormalizeToLength_Metropolis(p->origin, moby->forward, 0.5f);
        {
            UyaQuadword result, offset;

            __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3" : "=j"(result), "=j"(offset)
                     : "m"(*(UyaQuadword *)p->origin), "m"(*(UyaQuadword *)moby->pos));
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(offset));
            __asm__ ("sqc2 %3,%0"
                     : "=m"(*(UyaQuadword *)p->origin), "+m"(p->bob), "+m"(p->timer) : "j"(result));
        }

        p->bob = 0.f;
        p->timer = 0;
        p->phase = randomFloatRange_Metropolis(0.f, 3.14159265f);
        p->time = 0.f;
        p->flags = 0;
        for (j = 0; j < 4; j++) {
            p->seed[j] = randomIntMod_Metropolis(255);
            p->life[j] = 90;
        }
        for (k = 3; k >= 0; k--)
            p->parts[k] = 0;

        if (!D_00249780) {
            matrixFromEuler3x3_Metropolis(moby->right, moby->angles);
            D_00249780 = moby;
            moby->opacity = 255;

            vecNormalizeToLength_Metropolis(D_00249790, moby->right, 0.25f);
            *(UyaQuadword *)D_002497D0 = *(UyaQuadword *)moby->forward;
            vecNormalizeToLength_Metropolis(D_002497A0, moby->up, 0.25f);
            *(UyaQuadword *)D_002497E0 = *(UyaQuadword *)moby->right;
            vecNormalizeToLength_Metropolis(D_002497B0, moby->forward, 0.25f);
            *(UyaQuadword *)D_002497F0 = *(UyaQuadword *)moby->up;
            {
                UyaQuadword result = loadVector(moby->right);

                __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(loadVector(moby->forward)));
                __asm__ ("sqc2 %1,%0" : "=m"(D_002497C0) : "j"(result));
            }
            vecNormalizeToLength_Metropolis(D_002497C0, D_002497C0, 0.25f);
            vecCross_Metropolis(D_00249800, diagonal, moby->up);
        }

        azimuth = randomFloatRange_Metropolis(0.f, 6.2831853f);
        elevation = randomFloatRange_Metropolis(-1.5707964f, 1.5707964f);
        vecFromSphericalAngles_Metropolis(p->axis, 1.f, azimuth, elevation);
        p->axis[3] = randomSignedFloatRange_Metropolis(0.785398f, 1.5707964f);
    }
    /* Fall through to synchronize with the owner. */
    case 1: {
        Moby *owner = moby->owner;

        *(UyaQuadword *)moby->pos = *(UyaQuadword *)owner->pos;
        *(UyaQuadword *)p->origin = *(UyaQuadword *)owner->pos;
        effectMotionOffsetAlongAxis_Metropolis(moby->pos, p->origin, p->origin, -0.5f);
        moby->state = 2;
    }
    /* Fall through to the first orbit update. */
    case 2:
        *(UyaQuadword *)p->origin = *(UyaQuadword *)moby->pos;
        p->origin[2] += 0.5f;
        for (i = 0; i < 4; i++) {
            Part *part = p->parts[i];

            if (part) {
                Orbit *o = &part->orbit;
                float speed;
                float sine = vaFastSinf_Metropolis(o->phase);

                speed = D_00246B10[i];
                o->radius = sine * 0.15f + 0.25f;
                o->phase = angleAddWrapPi_Metropolis(o->phase, speed);
            }
        }

        p->bob = vaFastSinf_Metropolis(p->phase) * 0.06f;
        p->phase = angleAddWrapPi_Metropolis(p->phase, 0.034906585f);
        if (D_00249780 == moby)
            weaponPickup1af3RefreshGlobalOrbitVectors_Metropolis();

        *(UyaQuadword *)probe = *(UyaQuadword *)moby->pos;
        effectMotionOffsetAlongAxis_Metropolis(moby->pos, probe, probe, -0.5f);
        probe[3] = 1.f;
        if (playerProbeNearestActiveCollisionVolume_Metropolis(probe, 0, 48.f) >= 0) {
            queueDeferredCallback_Metropolis(weaponPickup1af3InitEffectTex_Metropolis, moby);
            vecDistance3_Metropolis(moby->pos, D_0024A040);
            for (n = 0; n < 4; n++) {
                weaponPickup1af3BuildPartAnchorPosition_Metropolis(moby, anchor, n);
                func_003D0170(moby, anchor, n);
            }
        }
        break;
    case 3:
        weaponPickup1af3UpdateAttachedToPlayer_Metropolis(moby);
        break;
    case 4:
        if (D_00249780 == moby)
            weaponPickup1af3RefreshGlobalOrbitVectors_Metropolis();
        break;
    }
}
