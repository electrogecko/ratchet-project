// shelf-compile-profile: g64_opt_stack_vu0_ps2eeas_g64
// shelf-hoist-only: D_001D7AA8

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern u8 *D_247FC0[16];
extern u8 D_0024A040[][1120];
extern UyaQuadword D_247F80[4];
extern int *D_002412A0;
extern int g_splitScreenLast, D_243340, D_001D7AA8;
extern void cameraUpdatePrimaryFadeScalar_Metropolis(int);
extern void cameraUpdateSecondaryFadeScalar_Metropolis(int);
extern void cameraUpdatePlayerViewportBounds_Metropolis(int);
extern void cameraUpdatePerPlayerViewSmoothing_Metropolis(int, int);
extern int cameraSelectAndUpdateActiveContext_Metropolis(int);
extern void cameraPrepareContextTransition_Metropolis(u8 *);
extern void cameraUpdatePendingContextBlend_Metropolis(u8 *);
extern void matrixExtractEulerLikeRotation_Metropolis(u8 *, u8 *);
extern void cameraApplyPerViewImpulseOffset_Metropolis(int, u8 *, int);
extern void cameraUpdateObstructionProbe_Metropolis(int);
extern void cameraUpdateScreenEffectBlend_Metropolis(u8 *);
extern void cameraUpdateProjectionScaleController_Metropolis(int);
extern int vaFastDecTimeInt_Metropolis(int *);
extern void gfxUpdateTerrainLodDistances_Metropolis(int);
extern void cameraBuildViewMatrixForSlot_Metropolis(int);

#define SPECIAL (*(u8 **)(view + 244))
#define TRANSITION (*(short *)(slot + 672))

void cameraUpdateAllPlayersAndDefaultView_Metropolis(void)
{
    int saved[16];
    int i, j, k;

    /* Temporarily detach live objects and discard stale entries. */
    for (j = 0; j < 16; j++) {
        u8 *obj = D_247FC0[j];
        if (!obj)
            continue;
        if (obj[32] == 254) {
            D_247FC0[j] = 0;
            continue;
        }
        if (obj[32] == 253) {
            D_247FC0[j] = 0;
            continue;
        }
        saved[j] = *(int *)(obj + 152);
        *(int *)(obj + 152) = 0;
    }

    for (i = 0; i < *D_002412A0; i++) {
        u8 *slot = D_0024A040[i];
        u8 *view = slot + 336;
        u8 *ctx;

        if (*(int *)(view + 256) == 49 && SPECIAL)
            *(int *)(SPECIAL + 152) = 0;
        (*(int *)(slot + 1108))++;
        cameraUpdatePrimaryFadeScalar_Metropolis(i);
        cameraUpdateSecondaryFadeScalar_Metropolis(i);
        cameraUpdatePlayerViewportBounds_Metropolis(i);
        cameraUpdatePerPlayerViewSmoothing_Metropolis(i, 0);
        cameraSelectAndUpdateActiveContext_Metropolis(i);

        ctx = *(u8 **)(slot + 80);
        if (*(int *)(slot + 1112) > 0)
            TRANSITION = 0;
        if (TRANSITION == 1 || TRANSITION == 2)
            cameraPrepareContextTransition_Metropolis(*(u8 **)(slot + 84));
        if (TRANSITION == 3)
            cameraUpdatePendingContextBlend_Metropolis(ctx);
        else {
            *(UyaQuadword *)slot = *(UyaQuadword *)(ctx + 48);
            *(UyaQuadword *)(slot + 896) = *(UyaQuadword *)ctx;
            *(UyaQuadword *)(slot + 912) = *(UyaQuadword *)(ctx + 16);
            *(UyaQuadword *)(slot + 928) = *(UyaQuadword *)(ctx + 32);
        }

        matrixExtractEulerLikeRotation_Metropolis(slot + 896, slot + 16);
        cameraApplyPerViewImpulseOffset_Metropolis(i, slot + 32, 0);
        cameraApplyPerViewImpulseOffset_Metropolis(i, slot + 48, 1);
        cameraApplyPerViewImpulseOffset_Metropolis(i, slot + 64, 2);
        cameraUpdateObstructionProbe_Metropolis(i);
        cameraUpdateScreenEffectBlend_Metropolis(slot);
        cameraUpdateProjectionScaleController_Metropolis(i);
        clearQuadword(slot + 1040);
        if (*(int *)(view + 256) == 49 && SPECIAL)
            *(int *)(SPECIAL + 152) = *(int *)(*(u8 **)(SPECIAL + 36) + 16);
        D_247F80[i] = *(UyaQuadword *)slot;
        vaFastDecTimeInt_Metropolis((int *)(slot + 1112));
    }

    if (!g_splitScreenLast || (*(u8 **)(D_0024A040[0] + 80) &&
        *(short *)(*(u8 **)(D_0024A040[0] + 80) + 134) == 33)) {
        D_001D7AA8 = D_243340;
        gfxUpdateTerrainLodDistances_Metropolis(0);
        cameraBuildViewMatrixForSlot_Metropolis(0);
    }

    for (k = 0; k < 16; k++) {
        u8 *obj = D_247FC0[k];
        if (obj)
            *(int *)(obj + 152) = saved[k];
    }
}

#undef SPECIAL
#undef TRANSITION
