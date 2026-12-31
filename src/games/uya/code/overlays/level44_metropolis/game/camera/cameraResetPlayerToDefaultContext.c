// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DCD4C

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern u8 D_0024A040[][1120], D_00253E50[][1920];
extern int D_001DCD4C, D_002412E4;
extern u8 *vaGetMissionDef_Metropolis(void);
extern void playerSnapshotNetworkState_Metropolis(u8 *);
extern u8 *cameraFindPlayerContextByMode_Metropolis(int, int);
extern void cameraUpdatePerPlayerViewSmoothing_Metropolis(int, int);
extern void cameraDispatchModeResetCallback_Metropolis(u8 *);
extern void cameraRefreshPlayerViewMatrices_Metropolis(int);
extern void cameraResetProjectionScaleController_Metropolis(int);

static inline void copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

#define CONTEXT (*(u8 **)(slot + 80))

void cameraResetPlayerToDefaultContext_Metropolis(int player, int clearField454)
{
    u8 *slot = D_0024A040[player];
    u8 *mission = vaGetMissionDef_Metropolis();
    u8 *ctx;

    if (*(int *)(mission + 9520))
        playerSnapshotNetworkState_Metropolis(mission);
    else {
        *(int *)(slot + 576) = D_001DCD4C;
        *(int *)(slot + 644) = D_002412E4;
    }

    if (CONTEXT) {
        *(short *)(CONTEXT + 142) = 0;
        CONTEXT[125] = 0;
        *(short *)(CONTEXT + 126) = 0;
    }

    CONTEXT = cameraFindPlayerContextByMode_Metropolis(player, 0);
    *(short *)(CONTEXT + 142) = 1;
    *(u8 **)(CONTEXT + 112) = D_00253E50[player];
    CONTEXT[125] = 0;
    *(short *)(slot + 672) = 0;
    cameraUpdatePerPlayerViewSmoothing_Metropolis(player, 1);
    if (clearField454)
        *(int *)(slot + 1108) = 0;
    cameraDispatchModeResetCallback_Metropolis(CONTEXT);
    cameraRefreshPlayerViewMatrices_Metropolis(player);

    ctx = CONTEXT;
    *(UyaQuadword *)slot = *(UyaQuadword *)(ctx + 48);
    copy3((float *)(ctx + 100), (float *)slot);
    copy3((float *)(slot + 96), (float *)(slot + 400));
    cameraResetProjectionScaleController_Metropolis(player);
}

#undef CONTEXT
