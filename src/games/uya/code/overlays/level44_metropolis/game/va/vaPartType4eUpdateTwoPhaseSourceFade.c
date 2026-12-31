// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas
// shelf-hoist-only: D_001D7E34

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float vecLength_Metropolis(const float *vector);
extern float D_001D7E34;
extern void effectMotionGetMovementAxisVector_Metropolis(void *unused, float *axis, int positive);
extern void vecCross_Metropolis(float *out, const float *a, const float *b);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void vecCopy4_Metropolis(float *out, float *src);

void vaPartType4eUpdateTwoPhaseSourceFade_Metropolis(unsigned char *part)
{
    unsigned char *state = part + 32;
    float delta[4] __attribute__((aligned(16)));
    float diff[4] __attribute__((aligned(16)));
    float side[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    int age, alpha;
    float t;
    register float *src __asm__("$5");
    register float *dest __asm__("$4");
    float *velocity;
    unsigned char *owner;
    register float *saved __asm__("$21");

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

    {
        unsigned rgba = ((unsigned)alpha << 24) | (*(unsigned *)(part + 4) & 0xffffff);
        velocity = (float *)(state + 12);
        /* Preserve the unaligned velocity pointer across the vector helper calls. */
        saved = velocity;
        __asm__ ("" : "+r"(saved), "+r"(velocity) : "r"(rgba));
        *(unsigned *)(part + 4) = rgba;
        dest = (float *)(part + 16);
    }
    {
        register UyaQuadword position __asm__("vf2") = loadParticleVector((float *)(part + 16));
        register UyaQuadword movement __asm__("vf1");
        register float x __asm__("$f1");

        /* Prepare the self-copy between the position load and XYZ staging. */
        __asm__ ("" : : "j"(position) : "memory");
        src = dest;
        __asm__ ("" : : "r"(src) : "memory");
        x = *(float *)(state + 12);
        delta[0] = x;
        delta[1] = velocity[1];
        delta[2] = velocity[2];
        delta[3] = 0.0f;
        movement = loadVector(delta);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(position) : "j"(movement));
        storeParticleVector((float *)(part + 16), position);
    }

    vecCopy4_Metropolis(dest, src);

    owner = *(unsigned char **)(state + 24);
    if (owner) {
        float x, y;
        storeLoadedDifferenceXYZ(diff, (float *)(owner + 16), (float *)(part + 16));
        x = diff[0];
        __asm__ ("abs.s %0,%0" : "+f"(x));
        if (x <= 2.0f) {
            y = diff[1];
            __asm__ ("abs.s %0,%0" : "+f"(y));
            if (y <= 2.0f) {
                effectMotionGetMovementAxisVector_Metropolis(axis, axis, 0);
                vecCross_Metropolis(side, diff, axis);
                vecNormalizeToLength_Metropolis(side, side, D_001D7E34);
                storeLoadedSumXYZ((float *)(part + 16), (float *)(part + 16), side);

                /* The inner test uses signed components, unlike the outer bounds. */
                if (diff[0] <= 0.5f && diff[1] <= 0.5f)
                    vecNormalizeToLength_Metropolis(delta, diff, 0.03f);
                else
                    vecNormalizeToLength_Metropolis(delta, diff, vecLength_Metropolis(delta));
                {
                    float z = delta[2] + 0.02f;
                    *(float *)(state + 12) = delta[0];
                    saved[1] = delta[1];
                    saved[2] = z;
                    delta[2] = z;
                }
            }
        }
    }

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10)))
        vaDeletePart_Metropolis(part);
}
