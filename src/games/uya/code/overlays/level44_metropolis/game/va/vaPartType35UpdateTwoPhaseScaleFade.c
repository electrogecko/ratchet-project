// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void vecCopy4_Metropolis(float *out, float *src);

void vaPartType35UpdateTwoPhaseScaleFade_Metropolis(unsigned char *part)
{
    unsigned char *state = part + 32;
    float delta[4] __attribute__((aligned(16)));
    int age, alpha;
    float t;
    float *velocity;
    float zero;

    part[8] += state[10];

    age = *(short *)(state + 8) - *(short *)(part + 10);
    if (age < 6) {
        float start = *(float *)(state + 4);
        t = age / 5.0f;
        *(float *)(part + 12) = start + ((*(float *)(part + 32) + start) * 0.5f - start) * t;
        {
            /* Keep the byte and converted peak live until the half-alpha subtraction. */
            register int peak __asm__("$3") = state[11];
            __asm__ ("" : "+r"(peak));
            {
                float initial = peak;
                int difference;
                __asm__ ("" : "+r"(peak) : "f"(initial));
                difference = (state[11] >> 1) - peak;
                alpha = initial + difference * t;
            }
        }
    } else {
        float end = *(float *)(part + 32);
        t = (float)*(short *)(part + 10) / (*(short *)(state + 8) - 6);
        *(float *)(part + 12) = end + ((end + *(float *)(state + 4)) * 0.5f - end) * t;
        alpha = 0.0f + (state[11] >> 1) * t;
    }

    *(unsigned *)(part + 4) = ((unsigned)alpha << 24) | (*(unsigned *)(part + 4) & 0xffffff);
    velocity = (float *)(state + 12);
    __asm__ ("" : "+r"(velocity));
    {
        register UyaQuadword position __asm__("vf2") = loadParticleVector((float *)(part + 16));
        register UyaQuadword movement __asm__("vf1");

        /* Velocity starts at an unaligned address. Stage xyz for VU0. */
        delta[0] = *(float *)(state + 12);
        delta[1] = velocity[1];
        delta[2] = velocity[2];
        delta[3] = 0.0f;
        movement = loadVector(delta);
        /* Reload the zero lane before modifying the position. */
        zero = *(volatile float *)&delta[3];
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(position) : "j"(movement));
        storeParticleVector((float *)(part + 16), position);
    }
    *(float *)(state + 20) -= *(float *)(state + 24);

    if (*(float *)(part + 28) != zero) {
    
    if (*(float *)(part + 28) == 2.0f)
            vecCopy4_Metropolis((float *)(part + 16), (float *)(part + 16));
        *(float *)(part + 28) = 2.0f;
    }

    if (*(float *)(part + 16) < 2.0f || *(float *)(part + 16) > 1021.0f ||
        *(float *)(part + 20) < 2.0f || *(float *)(part + 20) > 1021.0f ||
        *(float *)(part + 24) < 2.0f || *(float *)(part + 24) > 1021.0f) {
        vaDeletePart_Metropolis(part);
        return;
    }
    if (vaFastDecTimeShort_Metropolis((short *)(part + 10)))
        vaDeletePart_Metropolis(part);
}
