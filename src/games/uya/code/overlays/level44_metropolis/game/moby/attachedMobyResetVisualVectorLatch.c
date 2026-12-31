// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern float D_0037DC40[][12][4];

void attachedMobyResetVisualVectorLatch_Metropolis(unsigned char *moby)
{
    unsigned char *state = *(unsigned char **)(moby + 104);
    unsigned char *owner = *(unsigned char **)(state + 84);
    int slot = 0;
    float step[4] __attribute__((aligned(16)));
    register int i __asm__("$6");
    register float (*row)[4] __asm__("$5");
    register int stride __asm__("$5");
    register int offset __asm__("$4");
    int initial;
    register float *first __asm__("$3");
    register float (*cursor)[4] __asm__("$3");
    register UyaQuadword start __asm__("$4");
    register float *source __asm__("$5");

    if (owner)
        slot = *(int *)(owner + 9540);
    if (!state[88])
        return;
    state[88] = 0;
    *(float *)(state + 48) = 1.0f;
    source = (float *)(moby + 192);
    vecScale_Metropolis(step, source, -*(float *)(state + 48));

    /* The seed store and the cursor use independent row offsets. */
    stride = sizeof(D_0037DC40[0]);
    offset = slot * stride;
    __asm__ ("mult %0,%1,%2" : "=r"(initial) : "r"(slot), "r"(stride));
    i = 10;
    row = (float (*)[4])((char *)D_0037DC40 + offset);
    __asm__ ("" : "+r"(initial) : "r"(row));
    first = (float *)((char *)D_0037DC40 + initial);
    __asm__ ("" : : "r"(first), "r"(i) : "memory");
    start = *(UyaQuadword *)state;
    *(UyaQuadword *)first = start;

    cursor = row + 1;
    for (; i >= 0; ++cursor) {
        register UyaQuadword value __asm__("vf2");
        register UyaQuadword delta __asm__("vf1");
        __asm__ ("lqc2 %0,-16(%1)" : "=j"(value) : "r"(cursor[0]) : "memory");
        delta = loadVector(step);

        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(value) : "j"(delta), "r"(i) : "memory");
        --i;
        __asm__ ("" : : "r"(i));
        storeVector(cursor[0], value);
    }

    *(int *)(state + 60) = 0;
    *(int *)(state + 32) = 0;
    *(int *)(state + 36) = 0;
    *(int *)(state + 52) = 0;
    *(int *)(state + 44) = 0;
}
