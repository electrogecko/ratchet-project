// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *, const float *, float);
extern int vaCollLineFix_Metropolis(const float *, const float *, int, int, int);

int vecBlendByMaskAndNormalize_Metropolis(const float *a, const float *b, const float *start, const float *end,
    int mask, int source, int steps)
{
    float da[4] __attribute__((aligned(16)));
    float db[4] __attribute__((aligned(16)));
    float p[4] __attribute__((aligned(16)));
    float q[4] __attribute__((aligned(16)));
    float tmp[4] __attribute__((aligned(16)));
    float step = 1.0f / steps;
    float t = step;
    int i;

    register UyaQuadword x __asm__("vf1");
    register UyaQuadword y __asm__("vf2");

    x = loadVector(start);
    y = loadVector(a);
    __asm__("vsub.xyz %0,%0,%1" : "+j"(y) : "j"(x));
    storeVector(da, y);
    y = loadVector(b);
    x = loadVector(end);
    __asm__("vsub.xyz %0,%0,%1" : "+j"(y) : "j"(x));
    storeVector(db, y);

    for (i = 0; i < steps; ++i, t += step) {
        vecScale_Metropolis(p, da, t);
        vecScale_Metropolis(q, db, t);

        x = loadVector(start);
        y = loadVector(p);
        __asm__("vadd.xyz %0,%0,%1" : "+j"(y) : "j"(x));
        x = loadVector(end);
        /* Save the second endpoint before reusing vf1 for its scaled displacement. */
        *(UyaQuadword *)tmp = x;
        __asm__("sqc2 %1,%0" : "=m"(p) : "j"(y));
        x = loadVector(q);
        y = *(UyaQuadword *)tmp;
        __asm__("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(y));
        storeVector(q, x);

        if (vaCollLineFix_Metropolis(p, q, 0, mask, source))
            return 1;
    }
    return 0;
}
