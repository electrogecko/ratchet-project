// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DCDF0

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern u8 *g_cameraTargetModeTable;
extern u8 *D_001DCDF0;
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void memCopy_Metropolis(void *, void *, int);

void cameraPickCinematicMetadataTarget_Metropolis(u8 *camera)
{
    if (*(int *)(camera + 148) <= 0) {
        int i, count = 0;
        u8 *entry = *(u8 **)(g_cameraTargetModeTable + *(short *)(camera + 132) * 32 + 28);
        u8 *settings = camera + 116;
        int *targets = (int *)(entry + 32);
        register int index __asm__("$6");
        int *base;
        register unsigned offset __asm__("$3");
        int slot;

        for (i = 0; i < 9; i++)
            if (targets[i] != -1)
                count++;

        if (count == 1)
            index = 0;
        else
            index = randomIntRangeInclusive_Metropolis(0, count - 1);

        /* Retail falls back to the first entry if the chosen slot is empty. */
        base = targets;
        offset = index * 4;
        if (*(int *)((unsigned)base + offset) == -1)
            index = 0;
        offset = index * 4;
        slot = *(int *)((unsigned)base + offset);
        if (slot != -1) {
            u8 *target = D_001DCDF0 + slot * 128;
            *(UyaQuadword *)(camera + 48) = *(UyaQuadword *)(target + 48);
            *(UyaQuadword *)(camera + 64) = *(UyaQuadword *)(target + 112);
            memCopy_Metropolis(camera, target, 48);
        }

        *(short *)(settings + 10) = 0;
        *(short *)(entry + 68) = 30;
        *(short *)(entry + 72) = 0;
        *(short *)(entry + 70) = 0;
    }
}
