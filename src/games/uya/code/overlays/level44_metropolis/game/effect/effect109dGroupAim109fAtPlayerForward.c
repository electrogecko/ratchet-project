// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DBEE4 D_001DBE64

#include "metropolis_vector.h"

extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float D_001DBEE4;
extern float *D_001DBE64;

void effect109dGroupAim109fAtPlayerForward_Metropolis(unsigned char *parent, const unsigned char *owner)
{
    float forward[4] __attribute__((aligned(16)));
    unsigned char *state = *(unsigned char **)(parent + 0x68);
    unsigned char *control = *(unsigned char *const *)(owner + 0x68);
    unsigned char *player;
    register unsigned char *view __asm__("$3");

    player = *(unsigned char **)(control + 8);
    view = *(unsigned char **)(player + 0x2524);
    forward[0] = vaFastCosf_Metropolis(*(float *)(view + 0xF8)) * D_001DBEE4;
    player = *(unsigned char **)(control + 8);
    view = *(unsigned char **)(player + 0x2524);
    forward[1] = vaFastSinf_Metropolis(*(float *)(view + 0xF8)) * D_001DBEE4;
    forward[2] = 0.0f;
    forward[0] = -forward[0];
    forward[1] = -forward[1];

    /* The normalizer preserves the untouched fourth lane. */
    vecNormalizeToLength_Metropolis(forward, forward, *D_001DBE64);
    {
        UyaQuadword origin, result;

        /* Load the origin first, retaining the normalized vector's w lane. */
        __asm__ ("lqc2 %1,%2\n\tlqc2 %0,%3\n\tvadd.xyz %0,%0,%1"
                 : "=&j"(result), "=&j"(origin)
                 : "m"(*(const UyaQuadword *)(state + 0x330)), "m"(*(const UyaQuadword *)forward));
        storeVector((float *)(state + 0x350), result);
    }
}
