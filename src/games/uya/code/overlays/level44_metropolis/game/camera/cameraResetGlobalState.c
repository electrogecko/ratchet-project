// shelf-compile-profile: g64_opt_stack_eeas_loop6_g1
// shelf-hoist-only: D_001D6C78

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern u8 *D_247FC0[16];
extern u8 D_0024A040[][1120];
extern u8 D_24B2D0[][48][176];
extern u8 D_255C50[][48];
extern float D_001D6C78[4];
extern int D_00247ED4, D_00247EC0[4];
extern u8 *g_cameraTargetModeTable;
extern void cameraResetProjectionScaleController_Metropolis(int);
extern void func_00439670(int);
extern int cameraFindModeTableIndex_Metropolis(int);
extern void cameraResetPlayerToDefaultContext_Metropolis(int, int);

void cameraResetGlobalState_Metropolis(void)
{
    int player, i, j;

    for (i = 15; i >= 0; i--)
        D_247FC0[i] = 0;

    for (player = 0; player < 4; player++) {
        u8 *slot = D_0024A040[player];
        float *p;
        u8 *aux;

        *(int *)(slot + 1104) = 0;
        *(int *)(slot + 1108) = 0;
        cameraResetProjectionScaleController_Metropolis(player);
        *(int *)(slot + 84) = 0;
        clearQuadword(slot + 1040);
        *(short *)(slot + 672) = 0;

        p = (float *)(slot + 96);
        p[8] = 0;
        p[9] = 0;
        p[10] = 1.0f;
        p[11] = 1.0f;
        clearQuadword(slot + 176);
        *(UyaQuadword *)(slot + 144) = *(UyaQuadword *)(slot + 128);
        *(UyaQuadword *)(slot + 192) = *(UyaQuadword *)(slot + 400);
        *(UyaQuadword *)(slot + 160) = *(UyaQuadword *)(slot + 128);
        p[49] = 0;
        p[57] = 0;
        p[48] = 0;
        p[51] = 0;
        p[58] = 0;
        D_001D6C78[player] = 0.85f;
        p[43] = p[44] = p[45] = p[46] = p[47] = *(float *)(slot + 424);

        for (j = 0; j < 48; j++) {
            u8 *ctx = D_24B2D0[player][j];
            *(short *)(ctx + 142) = 0;
            *(int *)(ctx + 148) = player;
            D_255C50[player][j] = 0;
        }

        func_00439670(player);
        for (j = 0; j < D_00247ED4; j++) {
            u8 *ctx = D_24B2D0[player][j];
            u8 *record = (u8 *)((j << 5) + (unsigned)g_cameraTargetModeTable);
            u8 *obj = *(u8 **)(record + 28);
            *(short *)(ctx + 132) = j;
            *(u8 **)(obj + 4) = ctx;
            *(short *)(ctx + 142) = 0;
            ctx[137] = 0;
            *(short *)(ctx + 138) = 0;
            *(short *)(ctx + 130) = -1;
            *(short *)(ctx + 128) = -1;
            ctx[125] = 0;
            *(short *)(ctx + 126) = 0;
            *(float *)(ctx + 120) = -1.0f;
            ctx[124] = obj[28];
            *(int *)(ctx + 116) = obj[31];
            *(short *)(ctx + 134) = *(short *)(record + 12);
            D_255C50[player][j] = 1;
            *(short *)(ctx + 140) = cameraFindModeTableIndex_Metropolis(*(short *)(ctx + 134));
        }

        aux = slot + 1008;
        cameraResetPlayerToDefaultContext_Metropolis(player, 1);
        *(short *)(slot + 672) = 0;
        *(int *)(aux + 12) = 0;
        *(int *)(aux + 4) = 0;
        *(int *)(slot + 1008) = 0;
        *(int *)(aux + 16) = 0;
        D_00247EC0[player] = 0;
    }
}
