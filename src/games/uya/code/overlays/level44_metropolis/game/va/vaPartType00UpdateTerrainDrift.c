// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
extern int D_0024145C;
extern Vector D_00248830;
extern float D_00248840, D_00248838;
extern void vaDeletePart_Metropolis(unsigned char *);
extern float terrainSampleHeightAtWorldPosition_Metropolis(float *);

typedef struct {
    char pad[10];
    short time;
    int pad1;
    Vector pos, next, state;
} Particle;

void func_0048A508(unsigned char *part)
{
    Particle *p = (Particle *)part;
    float *state = (float *)(part + 48);
    float floor = state[3];
    Vector step, sample, other;
    int x, y;

    if (D_0024145C == 15) {
        if (p->pos[2] < floor) {
            vaDeletePart_Metropolis(part);
            return;
        }
    } else {
        if (p->pos[2] < floor || p->pos[0] < 0.0f || p->pos[1] < 0.0f || p->pos[0] > 1024.0f || p->pos[1] > 1024.0f)
            goto remove;
    }
    {
        UyaQuadword velocity = loadVector(state);
        UyaQuadword drift;
        __asm__ ("lqc2 %0,%1" : "=j"(drift) : "i"(D_00248830));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(velocity) : "j"(drift));
        storeVector(step, velocity);
    }

    x = (int)p->next[0];
    y = (int)p->next[1];
    {
        UyaQuadword v = loadVector(p->next);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(v) : "j"(loadVector(step)));
        __asm__ ("sqc2 %1,%0" : "=m"(p->next) : "j"(v));
    }
    {
        UyaQuadword v = loadVector(p->pos);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(v) : "j"(loadVector(step)));
        __asm__ ("sqc2 %1,%0" : "=m"(p->pos) : "j"(v));
    }

    if (p->time != 2 && (x != (int)p->next[0] || y != (int)p->next[1])) {
        *(UyaQuadword *)sample = *(UyaQuadword *)p->next;
        if (terrainSampleHeightAtWorldPosition_Metropolis(sample) < D_00248840)
            floor = D_00248840;
        else {
            *(UyaQuadword *)other = *(UyaQuadword *)p->next;
            floor = terrainSampleHeightAtWorldPosition_Metropolis(other);
        }
        if (p->next[2] < floor) {
remove:
            vaDeletePart_Metropolis(part);
            return;
        }
    }

    state[2] -= 0.00272222236f;
    state[3] = floor + D_00248838;
}
