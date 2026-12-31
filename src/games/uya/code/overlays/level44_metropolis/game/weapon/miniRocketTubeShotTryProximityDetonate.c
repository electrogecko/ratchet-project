// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { u8 pad[9508]; void *moby; } Player;

typedef struct {
    u8 pad[24];
    float radius;
    u8 pad1[20];
    Vector forward, offset;
    u8 pad2[8];
    Player *owner;
    u8 pad3[8], id, pad4[3], slot, pad5[3], disabled, active;
} Shot;

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 pad2[72];
    Shot *shot;
} Moby;

extern struct {
    int pad, host;
    u8 pad2[360];
    int busy;
    u8 pad3[1632], channel;
} D_001A5E50;
extern int D_00240730;
extern void vecScale_Metropolis(float *, float *, float);
extern float vecDistance_Metropolis(float *, float *);
extern int vaCollLineFix_Metropolis(float *, float *, int, void *, int);
extern void func_14AD08(int, int, int, int, int, void *);

/* Both predictions load the step before the source position. */
static inline void addStep(float *out, float *src, float *step)
{
    register UyaQuadword offset __asm__("vf2"), sum __asm__("vf1");
    __asm__ volatile ("lqc2 %0,%1" : "=j"(offset) : "m"(*(UyaQuadword *)step));
    __asm__ volatile ("lqc2 %0,%1" : "=j"(sum) : "m"(*(UyaQuadword *)src));
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(sum) : "j"(offset));
    storeVector(out, sum);
}

void miniRocketTubeShotTryProximityDetonate_Metropolis(Moby *obj, float *target,
                                                      float *direction, float distance)
{
    Shot *p = obj->shot;
    Vector step, ahead, predicted;
    u8 event[3];
    float gap;
    int detonate;

    if (p->active && !p->disabled && distance <= p->radius * 2.9f) {
        vecScale_Metropolis(step, p->forward, p->radius * 2.0f);
        addStep(ahead, obj->pos, step);
        vecScale_Metropolis(step, direction, 2.0f);
        addStep(predicted, target, step);
        storeLoadedSumXYZ(predicted, predicted, p->offset);

        if (vecDistance_Metropolis(predicted, ahead) <= p->radius &&
            !vaCollLineFix_Metropolis(ahead, predicted, 18, p->owner->moby, 0)) {
            gap = vecDistance_Metropolis(target, ahead);
            if (vaCollLineFix_Metropolis(ahead, target, 18, p->owner->moby, 0))
                return;

            detonate = 0;
            if (gap <= p->radius) {
                detonate = 1;
            } else {
                vecScale_Metropolis(step, p->forward, p->radius);
                addLoadedOffset(ahead, obj->pos, step);
                if (vecDistance_Metropolis(target, ahead) <= p->radius)
                    detonate = 1;
            }

            if (detonate) {
                event[0] = p->id;
                event[2] = p->slot;
                event[1] = 2;
                if (!D_001A5E50.busy)
                    func_14AD08(D_001A5E50.channel | 0xc0, D_001A5E50.host,
                                -1, D_00240730, 3, event);
            }
        }
    }
}
