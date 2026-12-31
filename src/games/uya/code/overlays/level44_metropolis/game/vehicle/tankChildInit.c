// shelf-compile-profile: g16_opt_stack_nosched1_ps2eeas_g32
// shelf-hoist-only: D_001DB4CC

#include "metropolis_quadword.h"
#include "uya_overlay_types.h"

extern UyaQuadword D_2440A0;
extern float D_001DB4CC;

void tankChildInit_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    register UyaQuadword *source __asm__("$5") = &D_2440A0;
    unsigned char *child = *(unsigned char **)(pvars + 0x160);

    clearQuadword(child + 0x270);
    *(float *)(child + 0x30C) = 40.0f;
    *(float *)(child + 0x308) = 40.0f;
    *(int *)(child + 0x310) = 0;

    {
        register UyaQuadword initial __asm__("$4");

        initial = *source;
        clearQuadword(pvars + 0x110);
        /* Keep the template live across the adjacent clear. */
        __asm__ ("" : "+r"(initial) : : "memory");
        *(int *)(pvars + 0x140) = 0;
        *(UyaQuadword *)(pvars + 0x100) = initial;
    }

    *(int *)(pvars + 0x144) = 0;
    *(float *)(pvars + 0x14C) = D_001DB4CC;
    *(int *)(pvars + 0x15C) = 0;
    *(int *)(pvars + 0x148) = 0;
    *(int *)(pvars + 0x150) = 0;
    *(int *)(pvars + 0x154) = 0;
    *(int *)(pvars + 0x158) = 0;
    *(int *)(pvars + 0x168) = 0;
    *(int *)(pvars + 0x164) = 0;
}
