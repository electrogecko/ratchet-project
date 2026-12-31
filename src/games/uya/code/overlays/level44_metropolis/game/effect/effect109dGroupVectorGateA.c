// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern float vecDistance3_Metropolis(const float *, const float *);

float effect109dGroupVectorGateA_Metropolis(const float *a, const float *b, float scale)
{
    float temp[2][4] __attribute__((aligned(16)));
    register float incoming __asm__("$f12") = scale;
    float saved;
    float distance;

    /* Retail stages the difference on the stack but passes the original
     * vectors to the distance helper. Keep scale in f12 through vsub. */
    {
        UyaQuadword x, y;

        __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3"
                 : "=j"(x), "=j"(y)
                 : "m"(*(const UyaQuadword *)a), "m"(*(const UyaQuadword *)b));
        __asm__ ("vsub.xyz %0,%0,%2" : "+j"(x), "+f"(incoming) : "j"(y) : "memory");
        storeVector(temp[1], x);
    }
    saved = incoming;
    __asm__ ("" : : "f"(saved) : "memory");
    *(UyaQuadword *)temp[0] = *(UyaQuadword *)temp[1];

    distance = vecDistance3_Metropolis(a, b);
    if (distance > saved * 3.0f)
        return 0.52359879f;
    if (distance > saved * 1.5f)
        return 1.04719758f;
    return 2.09439516f;
}
