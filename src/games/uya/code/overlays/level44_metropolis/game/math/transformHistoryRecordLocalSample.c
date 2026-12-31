// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector sample[2];
    int time[2], index, pad;
    Vector velocity, acceleration, pad1[2], position, pad2, estimate;
    char pad3[80];
    float *threshold;
    int start, pad4, tick;
    char pad5[72];
    int flags, pad6[3], last, pending;
    Vector saved;
} History;

extern float D_0024130C;
extern float transformHistoryMeasureSampleDelta_Metropolis(float *, float *, float *);
extern void vecScale_Metropolis(float *, float *, float);
extern void transformHistoryComputeCorrectionVectors_Metropolis(float *, float *, float *, float *, float *, int *, int *, int *);

void transformHistoryRecordLocalSample_Metropolis(History *h, float *sample, int time)
{
    Vector temp;
    int current = time;
    register int value __asm__("$4") = current;
    int i, j;
    register int first __asm__("$3");
    int *ta, *tb, *tc;
    float *a, *b;
    float distance;
    register int stamp __asm__("$6");

    if ((value >> 9) != (h->last >> 9) && h->last != -1 && (value & 511) < 256) {
        register int pending __asm__("$2") = value + 245;
        {
            UyaQuadword saved = *(UyaQuadword *)sample;
            h->pending = pending;
            *(UyaQuadword *)h->saved = saved;
        }
    }

    tc = &current;
    i = h->index;
    j = i + 1;
    j %= 2;
    stamp = current;
    h->last = stamp;
    ta = &h->time[i];
    a = h->sample[i];
    b = h->sample[j];
    tb = &h->time[j];
    first = *ta;
    if (stamp < first)
        return;
    if (stamp < *tb) {
        /* Exchange the middle sample with the caller when it arrives late. */
        int old = *tb;
        *tb = stamp;
        current = old;
        *(UyaQuadword *)temp = *(UyaQuadword *)b;
        *(UyaQuadword *)b = *(UyaQuadword *)sample;
        *(UyaQuadword *)sample = *(UyaQuadword *)temp;
    }

    distance = transformHistoryMeasureSampleDelta_Metropolis(a, b, sample);
    if ((h->flags & 4) || distance < *h->threshold) {
        float dt = (current - *tb) / (D_0024130C * 1000.0f);
        {
            register UyaQuadword right __asm__("vf2") = loadVector(b);
            register UyaQuadword left __asm__("vf1") = loadVector(sample);
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(left) : "j"(right));
            storeVector(h->velocity, left);
        }
        vecScale_Metropolis(h->velocity, h->velocity, 1.0f / dt);
        clearQuadword(h->acceleration);
    } else {
        transformHistoryComputeCorrectionVectors_Metropolis(
            h->velocity, h->acceleration, a, b, sample, ta, tb, tc);
    }

    *(UyaQuadword *)a = *(UyaQuadword *)sample;
    *ta = current;
    h->index = (h->index + 1) % 2;
    {
        int latest = *tc;
        UyaQuadword pos = *(UyaQuadword *)sample;
        *(UyaQuadword *)h->estimate = pos;
        h->tick = latest;
        *(UyaQuadword *)h->position = pos;
        h->start = latest;
    }
}
