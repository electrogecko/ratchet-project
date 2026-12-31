// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector origin, pos;
    char pad[80];
    float distance, strength;
    char pad1[69];
    unsigned char alpha;
    char pad2[34];
    Vector facing;
} Moby;

extern int D_00242B3C;
extern Vector D_0025BA20;
extern int vaCollLineFix_Metropolis(float *, float *, int, int, int);
extern void vecScale3_Metropolis(float *, float *, float);
extern void vecScale_Metropolis(float *, float *, float);
extern float vecDot3_Metropolis(float *, float *);

void mobyRefreshEffectFacingVector_Metropolis(Moby *m)
{
    Vector a, b, delta;

    if (!D_00242B3C) {
        if (m->facing[2] < 0.9f)
            goto clear;
        *(UyaQuadword *)a = *(UyaQuadword *)m->pos;
        a[2] -= 16.0f;
        if (a[2] < 0.5f)
            a[2] = 0.5f;
        *(UyaQuadword *)b = *(UyaQuadword *)m->pos;
        b[2] += 0.5f;
        if (!vaCollLineFix_Metropolis(b, a, 34, 0, 0))
            goto clear;
        m->distance = D_0025BA20[2] - m->pos[2];
        m->strength = m->origin[3] * (1.0f / 4096.0f);
    } else {
        vecScale3_Metropolis(a, m->origin, 1.0f / 1024.0f);
        vecScale_Metropolis(b, m->facing, -8.0f);
        {
            register UyaQuadword origin __asm__("vf1"), step __asm__("vf2");
            __asm__ volatile("lqc2 %0,%1" : "=j"(origin) : "m"(*(UyaQuadword *)a));
            __asm__ volatile("lqc2 %0,%1" : "=j"(step) : "m"(*(UyaQuadword *)b));
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(origin) : "j"(step));
            storeVector(b, origin);
        }
        if (!vaCollLineFix_Metropolis(a, b, 34, 0, 0))
            goto clear;
        {
            register UyaQuadword pos __asm__("vf2") = loadVector(m->pos);
            register UyaQuadword hit __asm__("vf1");
            __asm__ ("lqc2 %0,%1" : "=j"(hit) : "m"(D_0025BA20[0]));
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(hit) : "j"(pos));
            storeVector(delta, hit);
        }
        m->distance = vecDot3_Metropolis(delta, m->facing);
        m->strength = 0.2f;
        m->alpha = 255;
    }
    return;

clear:
    *(int *)&m->distance = 0;
    *(int *)&m->strength = 0;
}
