// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned char *vaMobyCreateFunc_Metropolis(int oClass, int bytes);
extern float randomFloatRange_Metropolis(float min, float max);
extern int func_004C3A10(void *owner, const UyaQuadword *position, float x, float y, float z);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(unsigned char *moby);

unsigned char *gravityBombShot1Create_Metropolis(
    void *owner, const UyaQuadword *position, const UyaQuadword *velocity,
    int arg3, int arg4, int arg5)
{
    unsigned char *moby = vaMobyCreateFunc_Metropolis(0x108E, 128);
    if (moby) {
        unsigned char *state;
        int full = 255;

        *(short *)(moby + 0x32) = full;
        moby[0x30] = full;
        moby[0x20] = 0;
        state = *(unsigned char **)(moby + 0x68);
        *(UyaQuadword *)(moby + 0x10) = *position;
        *(UyaQuadword *)state = *velocity;
        *(float *)(moby + 0x2C) = 0.01f;
        *(int *)(state + 0x50) = arg5;
        *(float *)(state + 16) = randomFloatRange_Metropolis(0.05235988274216652f, 0.10471976548433304f);
        *(float *)(state + 20) = randomFloatRange_Metropolis(0.05235988274216652f, 0.10471976548433304f);
        *(float *)(state + 24) = 0.0f;
        *(void **)(state + 0x40) = owner;
        *(int *)(state + 0x4c) = arg4;
        *(int *)(state + 0x48) = arg3;
        *(int *)(state + 0x44) = func_004C3A10(moby, 0, 1.0f, 1.0f, 1.0f);
        *(void **)(moby + 0xB8) = owner;
        mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    }
    return moby;
}
