// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D7168 D_001D716C

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector axes[3], pos;
    char pad[124];
    int ignore;
    Vector offset, angles;
    unsigned short flags;
    char more[66];
    float dist, rate;
} Pose;

typedef struct {
    char pad[24];
    int object;
    char gap[20];
    Vector point;
} Collision;

extern Collision D_0025BA00;
extern Vector D_0025BA20[], D_0025BA30[];
extern float D_001D7168, D_001D716C;
extern float vecDot3_Metropolis(float *, float *);
extern float vecLength_Metropolis(float *);
extern float vaCollMovingSphere_Metropolis(float *, float *, float, int, int);
extern float springFloatToTarget_Metropolis(float *, float *, float, float, float, float);
extern void vecTransformByMatrix3_Metropolis(float *, float *, void *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int vaCollLineFix_Metropolis(float *, float *, int, int, int);
extern int vaCollMobysSphereFix_Metropolis(float *, float, int, int, int);
extern float vecDistance_Metropolis(float *, float *);
extern void matrixFromEuler3x3_Metropolis(void *, float *);
extern void matrixMultiply3x3_Metropolis(void *, void *, void *);

void aimPoseUpdateFromDirectionVectors_Metropolis(Pose *p, float *src, float *from)
{
    Vector point, start, delta, basePoint, nearPoint, end, hit;
    Vector matrix[3], saved;
    float diff;
    register float length __asm__("$f21");
    float *origin = point;
    float *begin = start;

    /* Retain both stack addresses across collision queries. */
    __asm__("" : "+r"(begin), "+r"(origin));
    *(UyaQuadword *)point = *(UyaQuadword *)src;
    *(UyaQuadword *)start = *(UyaQuadword *)from;
    *(UyaQuadword *)basePoint = *(UyaQuadword *)point;
    {
        register UyaQuadword pos __asm__("vf1");
        UyaQuadword other;
        __asm__("lqc2 %0,%2\n\tlqc2 %1,%3"
                : "=j"(pos), "=j"(other) : "m"(*(UyaQuadword *)point), "m"(*(UyaQuadword *)start));
        __asm__("vsub.xyz %0,%0,%1" : "+j"(pos) : "j"(other));
        storeVector(delta, pos);
    }

    diff = vecDot3_Metropolis(delta, delta);
    {
        register float len __asm__("$f0") = vecLength_Metropolis(p->offset);
        __asm__("abs.s %0,%0" : "+f"(diff), "+f"(len) : "f"(.01f));
        length = len;
    }
    if (diff > .01f) {
        float t = vaCollMovingSphere_Metropolis(begin, point, D_001D7168, 132, p->ignore);
        if (t < 1.f && (!D_0025BA00.object || t > 0.f))
            *(UyaQuadword *)point = *(UyaQuadword *)D_0025BA00.point;
    }

    if (length == 0.f) {
        *(UyaQuadword *)p->pos = *(UyaQuadword *)origin;
        return;
    }

    if (p->flags & 4) {
        p->flags &= ~4;
        springFloatToTarget_Metropolis(&p->dist, &p->rate, 0.f, 1.f / 45.f, 2.f / 45.f, 4.f / 3.f);
    } else {
        vecTransformByMatrix3_Metropolis(end, p->offset, p);
        vecNormalizeToLength_Metropolis(end, end, length + .5f);
        storeLoadedSumXYZ(end, end, basePoint);
        if (vaCollLineFix_Metropolis(origin, end, 4, p->ignore, 0)) {
            *(UyaQuadword *)hit = *(UyaQuadword *)D_0025BA20;
            /* The hit object sits eight bytes before the contact point. */
            if (*(int *)((unsigned)D_0025BA20 - 8) &&
                vaCollMobysSphereFix_Metropolis(p->pos, .51f, 0, p->ignore, 0))
                length = vecDistance_Metropolis(basePoint, hit) - .5f;
            else if (vaCollLineFix_Metropolis(origin, end, 2, p->ignore, 0)) {
                float distance = vecDistance_Metropolis(basePoint, D_0025BA20[0]);
                register float half __asm__("$f1") = .5f;

                length = distance - half;
            }
            if (length < 0.f) {
                *(UyaQuadword *)p->pos = *(UyaQuadword *)origin;
                return;
            }
        }
        if (length < p->dist) {
            p->dist = length;
            p->rate = 0.f;
        } else if (p->dist < length) {
            if (p->rate < 0.f)
                p->rate = 0.f;
            springFloatToTarget_Metropolis(&p->dist, &p->rate, length, 1.f / 180.f, 1.f / 180.f, 1.f / 3.f);
        }
    }

    vecTransformByMatrix3_Metropolis(p->pos, p->offset, p);
    vecNormalizeToLength_Metropolis(nearPoint, p->pos, p->dist - 1.f);
    vecNormalizeToLength_Metropolis(p->pos, p->pos, p->dist);
    /* Preserve both endpoints while offsetting the final sweep. */
    {
        register UyaQuadword add __asm__("vf2") = loadVector(basePoint);
        register UyaQuadword pos __asm__("vf1") = loadVector(p->pos);
        __asm__("vadd.xyz %0,%0,%1" : "+j"(pos) : "j"(add));
        __asm__ ("lqc2 %0,%1" : "=j"(add) : "m"(*(UyaQuadword *)origin), "j"(pos));
        __asm__("sqc2 %1,%0" : "=m"(*(UyaQuadword *)saved) : "j"(add) : "memory");
        __asm__("sqc2 %1,%0" : "=m"(*(UyaQuadword *)p->pos) : "j"(pos) : "memory");
    }
    {
        UyaQuadword extra;
        register UyaQuadword near __asm__("vf2") = loadVector(nearPoint);

        __asm__("lqc2 %0,%2\n\tvadd.xyz %1,%1,%0"
                : "=&j"(extra), "+j"(near) : "m"(*(UyaQuadword *)saved), "f"(D_001D716C));
        storeVector(nearPoint, near);
    }
    if (vaCollMovingSphere_Metropolis(nearPoint, p->pos, D_001D716C, 260, p->ignore) < 1.f)
        *(UyaQuadword *)p->pos = *(UyaQuadword *)D_0025BA30;

    matrixFromEuler3x3_Metropolis(matrix, p->angles);
    matrixMultiply3x3_Metropolis(p, p, matrix);
}
