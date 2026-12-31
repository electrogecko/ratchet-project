// shelf-compile-profile: g8_opt_stack_vu0_fpu2_recordpoints_ps2eeas

#include "metropolis_vector.h"

static inline void orderedStore(float *out, UyaQuadword value)
{
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(value) : "memory");
}

static inline void orderedSum(float *out, const float *vector, const float *offset)
{
    UyaQuadword result = *(const UyaQuadword *)vector;
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(*(const UyaQuadword *)offset));
    orderedStore(out, result);
}

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x90
    /* 0x00 */ Vector origin;
    /* 0x10 */ Vector end;
    /* 0x20 */ Vector first;
    /* 0x30 */ Vector last;
    /* 0x40 */ char pad[72];
    /* 0x88 */ int time;
} Record;

extern void func_00475240(float *, float *, float *, float *, float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void effectOClass18dfDrawVisualRecordEffectTex_Metropolis(void *, int, Vector *, int);

void effectOClass18dfUpdateVisualRecordSegments_Metropolis(void *moby, Record *r)
{
    Vector points[25], a, b, jitter, delta;
    int i;

    for (i = 0; i < 24; i++) {
        *(UyaQuadword *)a = *(UyaQuadword *)r->origin;
        *(UyaQuadword *)b = *(UyaQuadword *)r->end;
        orderedStore(delta, loadVector(r->last));
        orderedSum(a, a, r->first);
        orderedSum(b, b, delta);
        func_00475240(points[i], r->first, r->last, a, b, (float)i / 23.f);

        jitter[3] = 0;
        jitter[0] = randomFloatRange_Metropolis(-1.f, 1.f);
        jitter[1] = randomFloatRange_Metropolis(-1.f, 1.f);
        jitter[2] = randomFloatRange_Metropolis(-1.f, 1.f);
        vecNormalizeToLength_Metropolis(jitter, jitter, .075f);
        orderedSum(points[i], points[i], jitter);
    }

    /* Retail submits 25 slots but fills only the first 24 in this loop. */
    if (r->time >= 7)
        effectOClass18dfDrawVisualRecordEffectTex_Metropolis(moby,
                randomIntRangeInclusive_Metropolis(64, 128), points, 25);
    else
        effectOClass18dfDrawVisualRecordEffectTex_Metropolis(moby,
                randomIntRangeInclusive_Metropolis(0, 64), points, 25);
}
