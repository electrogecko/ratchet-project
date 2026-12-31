// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void cameraCopyPlayerAnchor_Metropolis(unsigned char *camera, float *out);

int cameraResolveModeOffset_Metropolis(unsigned char *camera, const float *offset, float *out, int mode)
{
    float anchor[4] __attribute__((aligned(16)));
    float *base = (float *)(*(unsigned char **)(camera + 0x70) + 0x60);
    int result = 1;

    /* Modes 6-7 and 3-5 have separate entries in the retail switch. */
    switch (mode) {
    case 6:
    case 7:
        addLoadedOffset(out, offset, base);
        result = 0;
        break;
    case 3:
    case 4:
    case 5:
        addLoadedOffset(out, offset, base);
        result = 0;
        break;
    case 1:
        cameraCopyPlayerAnchor_Metropolis(camera, anchor);
        addLoadedOffset(out, offset, anchor);
        break;
    default:
        addLoadedOffset(out, offset, base);
        break;
    }
    return result;
}
