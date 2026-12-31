// shelf-compile-profile: g8_opt_stack_vu0_fpu2_history_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x190
    /* 0x000 */ char pad[48];
    /* 0x030 */ Vector velocity;
    /* 0x040 */ Vector acceleration;
    /* 0x050 */ Vector reserved[2];
    /* 0x070 */ Vector origin;
    /* 0x080 */ Vector gap;
    /* 0x090 */ Vector pos;
    /* 0x0a0 */ Vector speed;
    /* 0x0b0 */ Vector change;
    /* 0x0c0 */ char pad2[52];
    /* 0x0f4 */ int start;
    /* 0x0f8 */ int unused;
    /* 0x0fc */ int updated;
    /* 0x100 */ char pad3[92];
    /* 0x15c */ int deadline;
    /* 0x160 */ Vector samples[3];
} History;

extern int D_001A5F78[];
extern float D_0024130C;
extern void vecScale_Metropolis(float *, float *, float);

void transformHistoryTick_Metropolis(History *h)
{
    Vector pos, speed, linear, quadratic, step, saved, origin;
    register UyaQuadword x __asm__("vf1");
    UyaQuadword y;
    int now = *D_001A5F78;
    float t, inv, scale;
    int elapsed;
    register float *velocity __asm__("$16");

    if (now == h->updated)
        return;
    if (h->deadline >= 0 && now >= h->deadline) {
        *(UyaQuadword *)h->samples[2] = *(UyaQuadword *)h->samples[1];
        *(UyaQuadword *)h->samples[1] = *(UyaQuadword *)h->samples[0];
        h->deadline = -1;
    }

    /* Extrapolate from the original sample. */
    t = (now - h->start) / (D_0024130C * 1000.f);
    *(UyaQuadword *)pos = *(UyaQuadword *)h->pos;
    *(UyaQuadword *)speed = *(UyaQuadword *)h->speed;
    velocity = h->speed;
    vecScale_Metropolis(linear, h->velocity, t);
    vecScale_Metropolis(quadratic, h->acceleration, .5f * t * t);
    y = loadVector(quadratic);
    x = loadVector(linear);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(y));
    storeVector(origin, loadVector(h->origin));
    storeVector(step, x);
    __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3" : "=j"(y), "=j"(x)
             : "m"(*(UyaQuadword *)pos), "m"(*(UyaQuadword *)step));
    __asm__ ("sqc2 %2,%1\n\tlqc2 %0,%3"
             : "=j"(y), "=m"(*(UyaQuadword *)saved) : "j"(y), "m"(*(UyaQuadword *)origin));
    __asm__ ("vadd.xyz %0,%1,%0" : "+j"(x) : "j"(y));
    __asm__ ("sqc2 %2,%0" : "=m"(*(UyaQuadword *)h->pos), "+m"(h->updated) : "j"(x));

    /* Retail subtracts the new value from the previous value. */
    elapsed = now - h->updated;
    scale = D_0024130C * 1000.f;
    x = loadVector(h->pos);
    __asm__ ("lqc2 %0,%1" : "=j"(y) : "m"(*(UyaQuadword *)saved), "j"(x));
    __asm__ ("vsub.xyz %0,%1,%0" : "+j"(x) : "j"(y));
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)h->speed) : "j"(x), "f"((float)elapsed), "f"(scale));
    t = elapsed / scale;
    inv = 1.f / t;
    vecScale_Metropolis(velocity, velocity, inv);

    y = loadVector(h->speed);
    __asm__ volatile ("lqc2 %0,%1" : "=j"(x) : "m"(*(UyaQuadword *)speed));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(x) : "j"(y));
    storeVector(h->change, x);
    vecScale_Metropolis(h->change, h->change, inv);
    h->updated = now;
}
