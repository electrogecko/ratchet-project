// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern unsigned char D_24A040[];

void cameraSnapshotTransitionStartVectors_Metropolis(int index)
{
    unsigned char *camera = D_24A040 + index * 0x460 + 0x2A0;

    if (!camera[2]) {
        *(UyaQuadword *)(camera + 0xC0) = *(UyaQuadword *)(camera + 0x50);
        if (camera[3] == 2)
            addLoadedOffset((float *)(camera + 0xC0),
                            (float *)(D_24A040 + index * 0x460 + 0x1C0),
                            (float *)(camera + 0xC0));
        *(UyaQuadword *)(camera + 0xD0) = *(UyaQuadword *)(camera + 0x60);
    }
}
