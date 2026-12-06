/* Camera-basis refresh and viewport-layout application (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct RenderViewportLayout {
    float scissorMinX;
    float scissorMaxX;
    float scissorMinY;
    float scissorMaxY;
    float widthScale;
    float heightScale;
    float centerX;
    float centerY;
    unsigned int projectionMode;
    float projectionScale;
} RenderViewportLayout;

typedef struct RenderMatrixQword {
    unsigned long long lo;
    unsigned long long hi;
} RenderMatrixQword;

extern unsigned char g_renderRebuildRightVector_Metropolis;              /* 0x241477 */
extern float g_renderCameraBasis_Metropolis[];                           /* 0x249fe0 */
extern float g_renderViewMatrix_Metropolis[];                            /* 0x249e80 */
extern float g_renderViewProductA_Metropolis[];                          /* 0x249ec0 */
extern float g_renderViewProductB_Metropolis[];                          /* 0x249f00 */
extern float g_renderViewProductC_Metropolis[];                          /* 0x249f40 */
extern float g_renderScaledViewBasis_Metropolis[];                       /* 0x249f80 */
extern float g_renderCameraScaleSource_Metropolis[];                     /* 0x249fc0 */
extern float g_renderProjectionState_Metropolis[];                       /* 0x259980 */
extern float g_renderVuCameraMatrix_Metropolis[];                        /* 0x259c00 */
extern void vecCross_Metropolis(float *out, const float *a, const float *b); /* 0x451fd8 */
extern void matrixMultiply4x4_Metropolis(float *out, const float *left, const float *right); /* 0x452a90 */
extern void vecScale3_Metropolis(float scale, float *out, const float *in); /* 0x451f78 */
extern void vecScale_Metropolis(float scale, float *out, const float *in);  /* 0x451f48 */

extern short g_renderScreenWidth_Metropolis;                             /* 0x228850 */
extern short g_renderScreenHeight_Metropolis;                            /* 0x228852 */
extern const RenderViewportLayout g_renderViewportLayouts_Metropolis[];  /* 0x3a0ec0 */
extern int g_renderViewportWidth_Metropolis;                             /* 0x240480 */
extern int g_renderViewportHeight_Metropolis;                            /* 0x240484 */
extern int g_renderViewportCenterX_Metropolis;                           /* 0x240488 */
extern int g_renderViewportCenterY_Metropolis;                           /* 0x24048c */
extern int g_renderScreenXMinPacked_Metropolis;                          /* 0x240490 */
extern int g_renderScreenYMinPacked_Metropolis;                          /* 0x240494 */
extern int g_renderScreenXMaxPacked_Metropolis;                          /* 0x240498 */
extern int g_renderScreenYMaxPacked_Metropolis;                          /* 0x24049c */
extern float g_renderProjectionBaseScale_Metropolis;                     /* 0x259a30 */
extern int g_renderTerrainLodTableIndex_Metropolis;                      /* 0x241298 */
extern int g_renderTerrainLodValue_Metropolis;                           /* 0x243338 */
extern int g_renderTerrainLodValues_Metropolis[];                        /* 0x243340 */
extern void uiPropertySetDefaultScalePair_Metropolis(float width, float height); /* 0x4d7528 */
extern void vaSetScissor_Metropolis(int x0, int x1, int y0, int y1);    /* 0x4c1608 */
extern void renderRefreshProjectionScalars_Metropolis(void);             /* 0x448e00 */
extern void gfxUpdateTerrainLodDistances_Metropolis(int immediate);      /* 0x4b8910 */

#define PROJ_FLOAT(offset) g_renderProjectionState_Metropolis[(offset) / 4]
#define PROJ_INT(offset) (*(int *)((unsigned char *)g_renderProjectionState_Metropolis + (offset)))
#define PROJ_WORD(offset) (*(unsigned int *)((unsigned char *)g_renderProjectionState_Metropolis + (offset)))

/* renderRefreshCameraBasisVectors  720 bytes / 180 instructions
 * contract : () -> void; rebuilds view matrices and camera vectors from the current basis/projection state
 * confidence: high -- optional cross product, matrix lane placement, post-translation order, scales, copies, and 1024 lane are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : final matrix multiply aliases its output with its left input; helpers must preserve retail overlap behavior
 *
 * Basis storage is forward at +0x00, right at +0x10, and up at +0x20. When the rebuild byte is set,
 * right becomes `cross(up, forward)`. The view matrix stores `(-right,-up,forward)` by rows and a
 * conventional zero/zero/zero/one final row.
 *
 * ## TRANSLATION IS APPLIED IN A NON-SEQUENTIAL LANE ORDER
 *
 * After multiplying projection matrix +0x100 by the view matrix, retail updates the twelve XYZ
 * lanes in the explicit order retained below. Each row adds its W lane times +0x1a0/+0x1a4/+0x1a8.
 */
void renderRefreshCameraBasisVectors_Metropolis(void)
{
    float *forward = g_renderCameraBasis_Metropolis;
    float *right = g_renderCameraBasis_Metropolis + 4;
    float *up = g_renderCameraBasis_Metropolis + 8;
    float *view = g_renderViewMatrix_Metropolis;
    float *product = g_renderViewProductB_Metropolis;

    if (g_renderRebuildRightVector_Metropolis != 0) {
        vecCross_Metropolis(right, up, forward);
    }
    view[0] = -right[0]; view[1] = -up[0]; view[2] = forward[0]; view[3] = 0.0f;
    view[4] = -right[1]; view[5] = -up[1]; view[6] = forward[1]; view[7] = 0.0f;
    view[8] = -right[2]; view[9] = -up[2]; view[10] = forward[2]; view[11] = 0.0f;
    view[12] = 0.0f; view[13] = 0.0f; view[14] = 0.0f; view[15] = 1.0f;

    matrixMultiply4x4_Metropolis(g_renderViewProductA_Metropolis, &PROJ_FLOAT(0xC0), view);
    matrixMultiply4x4_Metropolis(product, &PROJ_FLOAT(0x100), view);
    product[2] += product[3] * PROJ_FLOAT(0x1A8);
    product[10] += product[11] * PROJ_FLOAT(0x1A8);
    product[12] += product[15] * PROJ_FLOAT(0x1A0);
    product[0] += product[3] * PROJ_FLOAT(0x1A0);
    product[1] += product[3] * PROJ_FLOAT(0x1A4);
    product[4] += product[7] * PROJ_FLOAT(0x1A0);
    product[5] += product[7] * PROJ_FLOAT(0x1A4);
    product[8] += product[11] * PROJ_FLOAT(0x1A0);
    product[9] += product[11] * PROJ_FLOAT(0x1A4);
    product[13] += product[15] * PROJ_FLOAT(0x1A4);
    product[14] += product[15] * PROJ_FLOAT(0x1A8);
    product[6] += product[7] * PROJ_FLOAT(0x1A8);

    matrixMultiply4x4_Metropolis(g_renderViewProductC_Metropolis, &PROJ_FLOAT(0x140), view);
    vecScale3_Metropolis(PROJ_FLOAT(0x1C0), g_renderScaledViewBasis_Metropolis, &PROJ_FLOAT(0x140));
    vecScale3_Metropolis(PROJ_FLOAT(0x1C4), g_renderScaledViewBasis_Metropolis + 4, &PROJ_FLOAT(0x150));
    *(RenderMatrixQword *)(g_renderScaledViewBasis_Metropolis + 8) = *(RenderMatrixQword *)&PROJ_FLOAT(0x160);
    *(RenderMatrixQword *)(g_renderScaledViewBasis_Metropolis + 12) = *(RenderMatrixQword *)&PROJ_FLOAT(0x170);
    matrixMultiply4x4_Metropolis(g_renderScaledViewBasis_Metropolis,
                                 g_renderScaledViewBasis_Metropolis, view);

    *(RenderMatrixQword *)(g_renderVuCameraMatrix_Metropolis + 0) = *(RenderMatrixQword *)(view + 0);
    *(RenderMatrixQword *)(g_renderVuCameraMatrix_Metropolis + 4) = *(RenderMatrixQword *)(view + 4);
    *(RenderMatrixQword *)(g_renderVuCameraMatrix_Metropolis + 8) = *(RenderMatrixQword *)(view + 8);
    vecScale_Metropolis(1024.0f, g_renderVuCameraMatrix_Metropolis + 12,
                        g_renderCameraScaleSource_Metropolis);
    g_renderVuCameraMatrix_Metropolis[15] = 1024.0f;
}

/* renderApplyViewportLayout  724 bytes / 181 instructions
 * contract : (layoutIndex) -> void; derives viewport/scissor/projection globals from one 40-byte layout record
 * confidence: high -- true one-argument ABI, every layout field, truncation, packed bounds, projection side effects, and tail calls are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : index is unchecked; projectionScale compounds the existing global on every call
 *
 * Ghidra invented two extra parameters from live FP/register state. Assembly proves the only input is integer
 * layoutIndex in `$a0`. Every float-to-int operation is an explicit `trunc.w.s`, independent of FCSR rounding.
 *
 * Packed screen bounds are based on 2048-centered GS coordinates and multiplied by sixteen. Scissor maxima
 * are the truncated scaled endpoints minus one. The record's final float multiplies, rather than replaces,
 * projection base scale +0xb0.
 */
void renderApplyViewportLayout_Metropolis(int layoutIndex)
{
    const RenderViewportLayout *layout = &g_renderViewportLayouts_Metropolis[layoutIndex];
    float width = (float)g_renderScreenWidth_Metropolis;
    float height = (float)g_renderScreenHeight_Metropolis;
    int scissorX0;
    int scissorX1;
    int scissorY0;
    int scissorY1;

    g_renderViewportWidth_Metropolis = (int)(width * layout->widthScale);
    g_renderViewportHeight_Metropolis = (int)(height * layout->heightScale);
    uiPropertySetDefaultScalePair_Metropolis(
        (float)g_renderViewportWidth_Metropolis,
        (float)g_renderViewportHeight_Metropolis);

    g_renderViewportCenterX_Metropolis = (int)(width * (layout->centerX + 0.5f));
    g_renderViewportCenterY_Metropolis = (int)(height * (layout->centerY + 0.5f));
    scissorX0 = (int)(width * layout->scissorMinX);
    scissorX1 = (int)(width * layout->scissorMaxX) - 1;
    scissorY0 = (int)(height * layout->scissorMinY);
    scissorY1 = (int)(height * layout->scissorMaxY) - 1;

    g_renderScreenXMinPacked_Metropolis =
        ((g_renderViewportCenterX_Metropolis + 0x800 - (g_renderScreenWidth_Metropolis >> 1)) -
         (g_renderViewportWidth_Metropolis >> 1)) * 16;
    g_renderScreenYMinPacked_Metropolis =
        ((g_renderViewportCenterY_Metropolis + 0x800 - (g_renderScreenHeight_Metropolis >> 1)) -
         (g_renderViewportHeight_Metropolis >> 1)) * 16;
    g_renderScreenXMaxPacked_Metropolis =
        g_renderScreenXMinPacked_Metropolis + g_renderViewportWidth_Metropolis * 16;
    g_renderScreenYMaxPacked_Metropolis =
        g_renderScreenYMinPacked_Metropolis + g_renderViewportHeight_Metropolis * 16;

    PROJ_INT(0x240) = scissorX0;
    PROJ_INT(0x244) = scissorX1;
    PROJ_INT(0x248) = scissorY0;
    PROJ_INT(0x24C) = scissorY1;
    vaSetScissor_Metropolis(scissorX0, scissorX1, scissorY0, scissorY1);

    PROJ_FLOAT(0x210) = width * layout->widthScale * 0.5f;
    PROJ_WORD(0x268) = layout->projectionMode;
    PROJ_FLOAT(0x214) = height * layout->heightScale * 0.5f;
    g_renderProjectionBaseScale_Metropolis *= layout->projectionScale;
    PROJ_FLOAT(0x1A4) = height * layout->centerY + 2048.0f;
    PROJ_FLOAT(0x21C) = PROJ_FLOAT(0x214) * 4.0f;
    PROJ_FLOAT(0x218) = PROJ_FLOAT(0x210) * 4.0f;
    PROJ_FLOAT(0x1A0) = width * layout->centerX + 2048.0f;
    renderRefreshProjectionScalars_Metropolis();
    g_renderTerrainLodValue_Metropolis =
        g_renderTerrainLodValues_Metropolis[g_renderTerrainLodTableIndex_Metropolis];
    gfxUpdateTerrainLodDistances_Metropolis(0);
}
