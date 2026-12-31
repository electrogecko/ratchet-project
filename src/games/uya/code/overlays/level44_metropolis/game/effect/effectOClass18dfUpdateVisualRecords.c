// shelf-compile-profile: g16_opt_stack_vu0_fpu2_ps2eeas_g8

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vec[4] __attribute__((aligned(16)));
typedef struct {
    Vec first, second, from, to;
    float a[3], aStep[3], aScale[3];
    float b[3], bStep[3], bScale[3];
    int lifetime;
    u8 *owner, *target;
    int remaining, duration, ready;
} Visual;
extern Visual D_386640[3];
extern Vec D_249770;
extern float angleAddWrapPi_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern float *mobyGetPVarStateObject_Metropolis(u8 *);
extern void mobyEffectMotionGetAxisVector_Metropolis(u8 *, float *, int);
extern void vecScale_Metropolis(float *, const float *, float);
extern void vecLerp3_Metropolis(float *, const float *, const float *, float);
extern int vaFastDecTimeInt_Metropolis(int *);

void effectOClass18dfUpdateVisualRecords_Metropolis(u8 *owner)
{
    Vec axis;
    int i;
    void *from = D_249770;
    Visual *records = D_386640;

    for (i = 0; i < 3; i++) {
        Visual *r = &records[i];

        if (r->owner != owner)
            continue;
        *(UyaQuadword *)r->from = *(UyaQuadword *)from;

        /* Both oscillators advance twice as fast during interpolation. */
        if (r->remaining) {
            r->a[0] = angleAddWrapPi_Metropolis(r->a[0], r->aStep[0] * 100.0f);
            r->a[1] = angleAddWrapPi_Metropolis(r->a[1], r->aStep[1] * 100.0f);
            r->a[2] = angleAddWrapPi_Metropolis(r->a[2], r->aStep[2] * 100.0f);
            r->b[0] = angleAddWrapPi_Metropolis(r->b[0], r->bStep[0] * 100.0f);
            r->b[1] = angleAddWrapPi_Metropolis(r->b[1], r->bStep[1] * 100.0f);
            r->b[2] = angleAddWrapPi_Metropolis(r->b[2], r->bStep[2] * 100.0f);
        } else {
            r->a[0] = angleAddWrapPi_Metropolis(r->a[0], r->aStep[0] * 50.0f);
            r->a[1] = angleAddWrapPi_Metropolis(r->a[1], r->aStep[1] * 50.0f);
            r->a[2] = angleAddWrapPi_Metropolis(r->a[2], r->aStep[2] * 50.0f);
            r->b[0] = angleAddWrapPi_Metropolis(r->b[0], r->bStep[0] * 50.0f);
            r->b[1] = angleAddWrapPi_Metropolis(r->b[1], r->bStep[1] * 50.0f);
            r->b[2] = angleAddWrapPi_Metropolis(r->b[2], r->bStep[2] * 50.0f);
        }

        r->first[0] = vaFastCosf_Metropolis(r->a[0]) * r->aScale[0];
        r->first[1] = vaFastSinf_Metropolis(r->a[1]) * r->aScale[1];
        r->first[2] = -vaFastSinf_Metropolis(r->a[2]) * r->aScale[2];
        r->second[0] = vaFastCosf_Metropolis(r->b[0]) * r->bScale[0];
        r->second[1] = vaFastSinf_Metropolis(r->b[1]) * r->bScale[1];
        r->second[2] = -vaFastSinf_Metropolis(r->b[2]) * r->bScale[2];

        if (r->target) {
            float *state = mobyGetPVarStateObject_Metropolis(r->target);
            if (state) {
                mobyEffectMotionGetAxisVector_Metropolis(r->target, axis, 1);
                vecScale_Metropolis(axis, axis, state[4]);
                storeSumXYZ(r->to, axis, (float *)(r->target + 16));
            } else {
                *(UyaQuadword *)r->to = *(UyaQuadword *)(r->target + 16);
            }
            vecLerp3_Metropolis(r->to, r->from, r->to, 1.0f - (float)r->remaining / r->duration);
        }

        if (vaFastDecTimeInt_Metropolis(&r->remaining)) {
            if (!r->ready)
                r->ready = 1;
            if (vaFastDecTimeInt_Metropolis(&r->lifetime))
                r->owner = 0;
        }
    }
}
