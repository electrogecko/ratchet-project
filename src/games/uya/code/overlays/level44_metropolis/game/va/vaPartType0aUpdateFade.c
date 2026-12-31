// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void vecScale_Metropolis(float *out, const float *src, float scale);

void func_0048B6F8(unsigned char *part)
{
    float *motion = (float *)(part + 32);
    unsigned int blue, alpha;
    int color;

    motion[7] += -0.04f;
    if (motion[7] <= 0.0f ||
        vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }
    *(float *)(part + 12) += 12000.0f;
    if (motion[6] < 0.225f)
        motion[6] += 0.0484f;

    /* Preserve the red and green bytes while replacing blue and alpha. */
    color = *(unsigned short *)(part + 4);
    blue = (int)(motion[6] * 255.0f);
    alpha = (int)(motion[7] * 255.0f);
    *(unsigned int *)(part + 4) = color | ((blue & 255) << 16) | (alpha << 24);
    advanceLoadedParticle((float *)(part + 16), (float *)(part + 16), motion);
    vecScale_Metropolis(motion, motion, 0.9f);
    part[8]--;
}
