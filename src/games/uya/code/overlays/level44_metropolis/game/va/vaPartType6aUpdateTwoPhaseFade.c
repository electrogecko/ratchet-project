// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_particle.h"

/* Keep the VU loads in order. The step supplies W and the position contributes XYZ. */
static inline UyaQuadword readStepVector(const float *src)
{
    UyaQuadword value;
    __asm__ volatile ("lqc2 %0,%1" : "=j"(value) : "m"(*(const UyaQuadword *)src));
    return value;
}

static inline void addParticleStep(float *position, const float *step)
{
    UyaQuadword offset = readStepVector(position);
    UyaQuadword result = readStepVector(step);

    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(offset) : "memory");
    storeParticleVector(position, result);
}

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecCopy4_Metropolis(float *out, const float *src);
extern unsigned int vaColorLerpFunc_Metropolis(unsigned int start, unsigned int end, float fraction);
extern float easeInverseSquare_Metropolis(float fraction);
extern float easeSquare_Metropolis(float fraction);

typedef struct {
    float velocity[3];
    unsigned int color;
    unsigned char spin;
    unsigned char duration;
    unsigned char alpha;
    unsigned char fading;
    float startSize;
    float endSize;
    float speed;
} TwoPhaseState;

static inline int roundParticleValue(float input)
{
    float rounded;
    int result;

    __asm__ ("cvt.w.s %0,%1" : "=&f"(rounded) : "f"(input));
    __asm__ ("mfc1 %0,%1" : "=r"(result) : "f"(rounded));
    return result;
}

void func_00497CE0(unsigned char *part)
{
    TwoPhaseState *state = (TwoPhaseState *)(part + 0x20);
    float delta[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float fraction;

    velocity[0] = state->velocity[0];
    velocity[1] = state->velocity[1];
    velocity[2] = state->velocity[2];
    velocity[3] = 0.0f;
    vecCopy4_Metropolis((float *)(part + 0x10), (float *)(part + 0x10));
    fraction = 1.0f - (float)*(short *)(part + 0xA) / state->duration;
    if (!state->fading) {
        *(unsigned int *)(part + 4) = vaColorLerpFunc_Metropolis(0x103080, state->color, fraction)
                                      | ((unsigned int)state->alpha << 24);
        *(float *)(part + 12) = state->startSize + (state->endSize - state->startSize) * fraction;
        vecScale_Metropolis(delta, velocity, state->speed * easeInverseSquare_Metropolis(fraction));
    } else {
        float fade = easeSquare_Metropolis(fraction);
        unsigned int alpha = roundParticleValue(state->alpha - state->alpha * fade);

        *(unsigned int *)(part + 4) = state->color | (alpha << 24);
        vecScale_Metropolis(delta, velocity, state->speed);
    }
    addParticleStep((float *)(part + 0x10), delta);
    part[8] += state->spin;
    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA))) {
        if (!state->fading) {
            state->fading = 1;
            state->duration = 20;
            *(short *)(part + 0xA) = 20;
        } else {
            vaDeletePart_Metropolis(part);
        }
    }
}
