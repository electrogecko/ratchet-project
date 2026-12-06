/* shelf-compile-profile: g8_opt_stack */

/* Small render-pass wrappers, dispatch, and fixed GIF-state references (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_renderGifPacketCursor_Metropolis;                 /* 0x249150 */
extern unsigned int *g_gfxWorldPassTag_Metropolis;                       /* 0x248f90 */
extern unsigned int *g_gfxDynamicPassTag_Metropolis;                     /* 0x248fb0 */
extern unsigned int g_gfxPagingState_Metropolis;                         /* 0x240470 */
extern unsigned int g_gfxPagingStateSource_Metropolis;                   /* 0x240474 */
extern int g_gfxPagingCounter_Metropolis;                                /* 0x24807c */
extern unsigned char *g_renderWorldContext_Metropolis;                   /* 0x248fa0 */
extern float *g_gfxTerrainPlayerTransforms_Metropolis;                   /* 0x244f30 */
extern unsigned char g_gfxWorldGifState_Metropolis[];                    /* 0x244730 */
extern unsigned char g_gfxDefaultGifState_Metropolis[];                  /* 0x244200 */
extern unsigned char g_gfxExtendedGifState_Metropolis[];                 /* 0x244230 */
extern void func_0x001264e0(int mode);
extern void gfxBuildWorldGeometryScratchContext_Metropolis(void);
extern void memOrBlock16_Metropolis(void *dst, int value, int bytes);     /* 0x451e98 */
extern void gfxFlushWorldGeometryDmaChain_Metropolis(void);
extern void gfxDrawDynamicModelOpaqueList_Metropolis(void *modelList);
extern void gfxDrawDynamicModelAlphaList_Metropolis(void *modelList);
extern void matrixInitScaled4x4_Metropolis(float scale, float *matrix);  /* 0x4526e0 */

/* gfxRenderWorldGeometryPass  26 instructions
 * contract : () -> void; reserves a root tag, resets paging state, builds world scratch, marks bucket memory, and flushes
 * confidence: high -- root pointer, 64-byte reservation, state copy, call arguments, and order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : scratch construction is an architectural VU/COP2 decline but the scalar orchestration is exact
 */

extern void gfxRenderWorldGeometryPass_Metropolis(void);
extern void gfxBeginDynamicModelPass_Metropolis(void);
extern void gfxDispatchDynamicModelDraw_Metropolis(int modelIndex);
extern void gfxEmitWorldGifStatePacket_Metropolis(void);
extern void gfxEmitDefaultGifStatePacket_Metropolis(void);
extern void gfxEmitExtendedGifStatePacket_Metropolis(void);

void gfxResetTerrainPlayerTransforms_Metropolis(void)
{
    int i;
    for (i = 0; i < 4; ++i)
        matrixInitScaled4x4_Metropolis(1.0f, g_gfxTerrainPlayerTransforms_Metropolis + i * 16);
}
