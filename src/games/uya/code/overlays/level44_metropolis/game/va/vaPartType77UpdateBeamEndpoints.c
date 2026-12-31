// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas
// shelf-hoist-only: D_001D7E48

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecCopy4_Metropolis(float *out, const float *src);
/* GP-relative second endpoint speed multiplier (overlay address 0x2436D8). */
extern float D_001D7E48;

typedef struct {
    float speed;
    float width;
    float endScale;
    short duration;
} BeamState;

#define BEAM_HEAD ((float *)(part + 16))
#define BEAM_TAIL ((float *)(part + 32))

void func_00498F48(unsigned char *part)
{
    BeamState *state = (BeamState *)(part + 0x30);
    float delta[4] __attribute__((aligned(16)));
    float fraction, speed;
    int life, fade;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    fraction = (float)*(short *)(part + 0xA) / state->duration;
    BEAM_HEAD[3] = state->width * (state->endScale + (1.0f - state->endScale) * fraction);
    speed = state->speed - 0.00972222257f;
    state->speed = speed;

    {
        register UyaQuadword dest __asm__("vf1");
        register UyaQuadword end __asm__("vf2");
        end = loadParticleVector(BEAM_TAIL);
        dest = loadParticleVector(BEAM_HEAD);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(dest) : "j"(end));
        storeVector(delta, dest);
    }
    delta[3] = 0.0f;
    vecNormalizeToLength_Metropolis(delta, delta, speed);
    {
        register UyaQuadword dest __asm__("vf1");
        register UyaQuadword shift __asm__("vf2");
        shift = loadVector(delta);
        dest = loadVector(BEAM_HEAD);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(dest) : "j"(shift));
        storeParticleVector(BEAM_HEAD, dest);
    }
    vecNormalizeToLength_Metropolis(delta, delta, state->speed * D_001D7E48);
    {
        register UyaQuadword dest __asm__("vf1");
        register UyaQuadword shift __asm__("vf2");
        shift = loadVector(delta);
        dest = loadVector(BEAM_TAIL);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(dest) : "j"(shift));
        storeParticleVector(BEAM_TAIL, dest);
    }
    vecCopy4_Metropolis(BEAM_HEAD, BEAM_HEAD);
    vecCopy4_Metropolis(BEAM_TAIL, BEAM_TAIL);

    life = *(short *)(part + 0xA);
    fade = part[8];
    if (life < fade) {
        unsigned int alpha = (unsigned int)(int)((float)life / fade * 127.0f) << 24;
        unsigned int *primary = (unsigned int *)(part + 4);
        unsigned int *secondary = (unsigned int *)(part + 12);

        *primary = alpha | (*primary & 0xFFFFFF);
        *secondary = alpha | (*secondary & 0xFFFFFF);
    }
}

#undef BEAM_HEAD
#undef BEAM_TAIL
