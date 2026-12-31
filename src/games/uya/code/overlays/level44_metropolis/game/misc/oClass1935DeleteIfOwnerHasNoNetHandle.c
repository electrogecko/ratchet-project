// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern int oClass1935DeleteForLocalPlayerSlot_Metropolis(void *moby);
extern void func_00410028(void);
extern void renderQueueScreenSpriteCallback_Metropolis(int (*callback)(void *), void *moby);
extern void renderQueuePreWorldGifCallback_Metropolis(void (*callback)(void), void *moby);

void oClass1935DeleteIfOwnerHasNoNetHandle_Metropolis(unsigned char *moby)
{
    unsigned char **owner = *(unsigned char ***)(moby + 104);
    float pos[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));

    /* Retail only deletes a non-null owner's object here. A null owner falls
     * through to the position reads below. */
    if (*owner && !*(int *)(*owner + 9560)) {
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }

    /* The temporary sum is discarded. Reload the owner after queueing. */
    *(UyaQuadword *)pos = *(UyaQuadword *)(*owner + 160);
    vecScale_Metropolis(delta, (float *)(*owner + 64), 0.8f);
    storeSumXYZ(pos, pos, delta);

    if (!moby[32]) {
        renderQueueScreenSpriteCallback_Metropolis(oClass1935DeleteForLocalPlayerSlot_Metropolis, moby);
        moby[32] = 1;
    }
    *(UyaQuadword *)(moby + 16) = *(UyaQuadword *)(*owner + 160);
    *(float *)(moby + 24) += 2.0f;
    renderQueuePreWorldGifCallback_Metropolis(func_00410028, moby);
}
