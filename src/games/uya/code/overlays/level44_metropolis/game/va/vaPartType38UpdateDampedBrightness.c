// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_particle.h"

extern void vaDeletePart_Metropolis(void *part);
extern void vecScale_Metropolis(float *out, const float *src, float scale);

void func_004924B8(unsigned char *part)
{
    float *velocity = (float *)(part + 0x20);
    float *position = (float *)(part + 0x10);
    int brightness;

    vecScale_Metropolis(velocity, velocity, 0.975f);
    advanceParticle(position, position, velocity);
    *(float *)(part + 0xC) += 6300.0f;
    brightness = part[4] - 4;
    if (brightness <= 0) {
        vaDeletePart_Metropolis(part);
        return;
    }
    *(unsigned int *)(part + 4) =
        0x60000000 | (brightness << 16) | (brightness << 8) | brightness;
}
