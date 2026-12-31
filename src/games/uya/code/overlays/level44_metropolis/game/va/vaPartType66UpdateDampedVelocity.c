// shelf-compile-profile: g8_opt_stack_vu0_noczd_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern int D_002412AC;
extern float D_00249E80[4];
extern float angleAddWrapPi_Metropolis(float a, float b);
extern float vaFastSinf_Metropolis(float angle);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern int vaCollLineFix_Metropolis(float *start, float *end, int flags, int owner, int hit);
extern float collSampleRaisedPointLineHit_Metropolis(float *pos, int flags, int mode, float height);

void vaPartType66UpdateDampedVelocity_Metropolis(unsigned char *part)
{
    unsigned char *state = part + 32;
    float *position = (float *)(part + 16);
    float *velocity = (float *)state;
    float point[4] __attribute__((aligned(16)));
    int fade;
    int ticks;

    vecScale_Metropolis(velocity, velocity, 0.9f);
    storeSumXYZ(position, position, velocity);

    if (*(float *)(part + 24) > *(float *)(state + 16) + 0.25f) {
        velocity[2] -= velocity[3];
        part[8] += state[22];
        if (D_002412AC % 10 == 0) {
            float wave;

            *(float *)(state + 28) = angleAddWrapPi_Metropolis(*(float *)(state + 28), 1.0f);
            wave = vaFastSinf_Metropolis(*(float *)(state + 28));
            vecNormalizeToLength_Metropolis(point, D_00249E80, wave * 0.0075f);
            storeSumXYZ(velocity, velocity, point);
        }
    } else {
        *(UyaQuadword *)point = *(UyaQuadword *)position;
        point[2] -= 0.35f;
        if (!vaCollLineFix_Metropolis(position, point, 2, 0, 0))
            *(float *)(state + 16) = collSampleRaisedPointLineHit_Metropolis(position, 0, 0, 0.5f);
    }

    fade = *(short *)(state + 20);
    ticks = *(short *)(part + 10);
    if (ticks < fade)
        *(unsigned *)(part + 4) = ((unsigned)(int)((float)ticks / fade * 128.0f) << 24) | 0x050505;
    else
        *(unsigned *)(part + 4) = 0x9F050505;
    if (vaFastDecTimeShort_Metropolis((short *)(part + 10)))
        vaDeletePart_Metropolis(part);
}
