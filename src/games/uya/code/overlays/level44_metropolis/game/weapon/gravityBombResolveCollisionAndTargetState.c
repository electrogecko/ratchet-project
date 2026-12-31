// shelf-compile-profile: g32_opt_stack_vu0_eeas_loop6_keep_g1

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[70];
    unsigned char type;
} Model;
typedef struct {
    char pad[16];
    Vector pos;
    int unused;
    Model *model;
    char gap[130];
    short oclass;
    char gap1[52];
    Vector up;
} Moby;
typedef struct {
    Vector normal, end, velocity;
    Moby *hit;
    int *ignored;
    int count;
    float radius, bounce, threshold;
    int unused, mask, reflectType5, hotspot, extend;
    float length;
} Shot;
typedef struct { char pad[9544]; int team; } Player;
extern Player *D_002494A0[8];
extern struct { char pad[24]; Moby *hit; char gap[64]; } D_0025BA00;
extern float D_0025BA20[], D_0025BA30[], D_0025BA40[];
extern void guiResolvePlayerRelativeVector_Metropolis(Player *, float *, float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void mode8RestoreTeamMobyTargets_Metropolis(int);
extern int vaCollsphereFix_Metropolis(float *, float, int, Moby *);
extern int vaCollLineFix_Metropolis(float *, float *, int, Moby *, int);
extern void mode8ClearTeamMobyTargets_Metropolis(void);
extern int vaCollHotspot_Metropolis(void);
extern void vecScale_Metropolis(float *, float *, float);
extern float vecDot3_Metropolis(float *, float *);
extern void vecReflectAcrossNormalIfIncoming_Metropolis(float *, float *, float *);

int gravityBombResolveCollisionAndTargetState_Metropolis(Shot *shot, int index)
{
    Vector relative, point, parallel, tangent;
    int collision, i;
    register int team __asm__("$16");
    int result = 0;

    guiResolvePlayerRelativeVector_Metropolis(D_002494A0[index], shot->hit->pos, relative);
    if (shot->extend) {
        vecNormalizeToLength_Metropolis(point, shot->hit->up, shot->length);
        storeSumXYZ(point, shot->end, point);
    } else {
        *(UyaQuadword *)point = *(UyaQuadword *)shot->end;
    }

    team = D_002494A0[index] ? D_002494A0[index]->team : -1;
    mode8RestoreTeamMobyTargets_Metropolis(team);
    if (vaCollsphereFix_Metropolis(point, shot->radius, shot->mask, shot->hit))
        collision = 1;
    else if (vaCollLineFix_Metropolis(shot->normal, shot->end, shot->mask, shot->hit, 0))
        collision = 2;
    else
        collision = 0;
    mode8ClearTeamMobyTargets_Metropolis();
    shot->hit = 0;

    if (collision) {
        shot->hotspot = vaCollHotspot_Metropolis();
        if (D_0025BA00.hit) {
            for (i = 0; i < shot->count; i++)
                if (D_0025BA00.hit->oclass == shot->ignored[i])
                    return 0;
            shot->hit = D_0025BA00.hit;
        }

        {
            register UyaQuadword value __asm__("$3") = *(UyaQuadword *)(collision == 1 ? D_0025BA30 : D_0025BA20);
            *(UyaQuadword *)shot->end = value;
        }
        /* Complete the endpoint copy before scaling the surface normal. */
        __asm__ ("" : : "m"(*(UyaQuadword *)shot->end));
        vecScale_Metropolis(shot->normal, D_0025BA40, 1.0f / 1024);
        vecNormalizeToLength_Metropolis(shot->normal, shot->normal, 1.0f);

        /* A shallow impact can also reflect from a type-5 model. */
        if (vecDot3_Metropolis(relative, shot->normal) < shot->threshold ||
            (shot->hit && shot->hit->model->type == 5 && shot->reflectType5)) {
            float projection;
            vecReflectAcrossNormalIfIncoming_Metropolis(shot->velocity, shot->velocity, shot->normal);
            projection = vecDot3_Metropolis(shot->velocity, shot->normal);
            vecScale_Metropolis(parallel, shot->normal, projection);
            {
                UyaQuadword b = loadVector(parallel);
                UyaQuadword v = loadVector(shot->velocity);
                __asm__ ("vsub.xyz %0,%0,%1" : "+j"(v) : "j"(b));
                storeVector(tangent, v);
            }
            vecScale_Metropolis(shot->velocity, parallel, shot->bounce);
            storeSumXYZ(shot->velocity, tangent, shot->velocity);
            result = 1;
        } else {
            result = 2;
            *(UyaQuadword *)shot->end = *(UyaQuadword *)D_0025BA20;
        }
    }
    return result;
}
