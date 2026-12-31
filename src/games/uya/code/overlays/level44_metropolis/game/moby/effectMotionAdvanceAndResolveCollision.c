// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector pad, pos;
} Moby;
typedef struct {
    char pad[28];
    int count;
    Vector hit, resolved, normal;
} Contact;

extern Vector D_0025BA20, D_0025BA30;
extern Contact D_0025BA00;
extern float vecLength_Metropolis(float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int vaCollLineFix_Metropolis(float *, float *, int, Moby *, int);
extern int vaCollsphereFix_Metropolis(float *, float, int, Moby *);
extern float vecLength3_Metropolis(float *);
extern float vaFastArcTan_Metropolis(float, float);

int effectMotionAdvanceAndResolveCollision_Metropolis(Moby *m, float *motion, int flags, float height, float radius, float drop)
{
    Vector old, from, to, step;
    int mask = ((unsigned)flags << 1) & 32;
    int result = 0;
    int i;
    float floor;
    Contact *contact;

    *(UyaQuadword *)old = *(UyaQuadword *)m->pos;
    storeLoadedSumXYZ(m->pos, m->pos, motion);
    if (vecLength_Metropolis(motion) > radius) {
        *(UyaQuadword *)from = *(UyaQuadword *)old;
        from[2] += height;
        vecNormalizeToLength_Metropolis(step, motion, radius);
        {
            register UyaQuadword vec __asm__("vf1"), position __asm__("vf2");
            __asm__ volatile("lqc2 %0,%1" : "=j"(vec) : "m"(*(UyaQuadword *)step));
            __asm__ volatile("lqc2 %0,%1" : "=j"(position) : "m"(*(UyaQuadword *)m->pos));
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(vec) : "j"(position));
            storeVector(to, vec);
        }
        to[2] += height;
        if (vaCollLineFix_Metropolis(from, to, mask, m, 0)) {
            register UyaQuadword offset __asm__("vf2") = loadVector(step);
            register UyaQuadword hit __asm__("vf1");
            __asm__ ("lqc2 %0,%1" : "=j"(hit) : "m"(D_0025BA20[0]));
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(hit) : "j"(offset));
            storeVector(m->pos, hit);
            m->pos[2] -= height;
            result = 1;
        }
    }

    for (i = 0; i < 6; i++) {
        *(UyaQuadword *)from = *(UyaQuadword *)m->pos;
        from[2] += height;
        if (vaCollsphereFix_Metropolis(from, radius, mask | 4, m)) {
            result |= 1;
            *(UyaQuadword *)m->pos = *(UyaQuadword *)D_0025BA30;
            m->pos[2] -= height;
        } else {
            break;
        }
    }

    *(UyaQuadword *)from = *(UyaQuadword *)m->pos;
    *(UyaQuadword *)to = *(UyaQuadword *)m->pos;
    from[2] += height;
    floor = m->pos[2] - drop;
    to[2] = floor - 0.05f;
    if (vaCollLineFix_Metropolis(from, to, mask | 2, m, 0) && D_0025BA00.count > 0) {
        float length;
        contact = &D_0025BA00;
        result |= 2;
        length = vecLength3_Metropolis(contact->normal);
        if (vaFastArcTan_Metropolis(contact->normal[2], length) > 0.5f)
            result |= 4;
        if (floor < contact->hit[2])
            m->pos[2] += (contact->hit[2] - floor) * 0.3f;
    }
    storeLoadedDifferenceXYZ(motion, m->pos, old);
    return result;
}
