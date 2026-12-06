/* Dynamic-model Euler updates and terrain LOD curve coefficients (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *g_renderWorldContext_Metropolis;                  /* 0x248fa0 */
extern float g_gfxDynamicModelRotationMatrix_Metropolis[16];            /* 0x248fc0 */
extern void matrixFromEuler4x4Scalar_Metropolis(float *out, const float *angles);

extern float g_gfxTerrainLodFar_Metropolis;                             /* 0x249030 */
extern float g_gfxTerrainLodMiddle_Metropolis;                          /* 0x249034 */
extern float g_gfxTerrainLodNear_Metropolis;                            /* 0x249038 */
extern int g_gfxTerrainLodFarFixed_Metropolis;                          /* 0x249040 */
extern int g_gfxTerrainLodMiddleFixed_Metropolis;                       /* 0x249044 */
extern int g_gfxTerrainLodNearFixed_Metropolis;                         /* 0x249048 */
extern float g_gfxTerrainLodDistanceScale_Metropolis;                   /* 0x259bb0 */
extern float g_gfxTerrainLodCurve_Metropolis[16];                       /* 0x3b8170 */
extern void memClearBlock16_Metropolis(void *dst, int bytes);

/* gfxUpdateDynamicModelRotation  69 instructions
 * contract : (modelIndex,steps) -> void; integrates three signed-halfword Euler lanes and rebuilds the shared rotation matrix
 * confidence: high -- upper-bound-free lookup, positive-step loop, halfword wrap/store order, scale, zero lanes, and matrix call are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative model indices and excessive step counts are unchecked; halfword integration wraps
 */
void gfxUpdateDynamicModelRotation_Metropolis(int modelIndex, int stepCount)
{
    unsigned char *model = *(unsigned char **)(g_renderWorldContext_Metropolis +
                                                0x20 + modelIndex * 4);
    short x = *(short *)(model + 4);
    short y = *(short *)(model + 6);
    short z = *(short *)(model + 8);
    float angles[4] = {0, 0, 0, 0};

    if (stepCount > 0) {
        do {
            x = (short)(x + *(short *)(model + 0x0A));
            y = (short)(y + *(short *)(model + 0x0C));
            z = (short)(z + *(short *)(model + 0x0E));
        } while (--stepCount != 0);
        *(short *)(model + 8) = z;
        *(short *)(model + 6) = y;
        *(short *)(model + 4) = x;
    }
    if (x != 0) angles[0] = (float)x * 0.0000958738f;
    if (y != 0) angles[1] = (float)y * 0.0000958738f;
    if (z != 0) angles[2] = (float)z * 0.0000958738f;
    matrixFromEuler4x4Scalar_Metropolis(g_gfxDynamicModelRotationMatrix_Metropolis, angles);
}

/* gfxRebuildTerrainLodCurve  82 instructions
 * contract : () -> void; converts three thresholds to fixed point and rebuilds a sparse 16-float piecewise curve table
 * confidence: high -- scaling, reciprocal pairs, truncating conversions, clear span, offsets, signs, and coefficients are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : equal thresholds divide by zero; NaN/out-of-range conversion follows target FPU behavior
 */
void gfxRebuildTerrainLodCurve_Metropolis(void)
{
    float farDistance = g_gfxTerrainLodFar_Metropolis * g_gfxTerrainLodDistanceScale_Metropolis;
    float middleDistance = g_gfxTerrainLodMiddle_Metropolis * g_gfxTerrainLodDistanceScale_Metropolis;
    float nearDistance = g_gfxTerrainLodNear_Metropolis * g_gfxTerrainLodDistanceScale_Metropolis;
    float farSlope = 1.0f / (farDistance - middleDistance);
    float nearSlope = 1.0f / (middleDistance - nearDistance);

    g_gfxTerrainLodFarFixed_Metropolis = (int)(g_gfxTerrainLodFar_Metropolis * 1024.0f);
    g_gfxTerrainLodNearFixed_Metropolis = (int)(g_gfxTerrainLodNear_Metropolis * 1024.0f);
    g_gfxTerrainLodMiddleFixed_Metropolis = (int)(g_gfxTerrainLodMiddle_Metropolis * 1024.0f);
    memClearBlock16_Metropolis(g_gfxTerrainLodCurve_Metropolis, 0x40);
    g_gfxTerrainLodCurve_Metropolis[0] = farSlope * 0.5f;
    g_gfxTerrainLodCurve_Metropolis[1] = -farSlope;
    g_gfxTerrainLodCurve_Metropolis[3] = farDistance;
    g_gfxTerrainLodCurve_Metropolis[4] = nearSlope * 0.5f;
    g_gfxTerrainLodCurve_Metropolis[5] = -nearSlope;
    g_gfxTerrainLodCurve_Metropolis[7] = middleDistance;
    g_gfxTerrainLodCurve_Metropolis[8] = middleDistance * farSlope * -0.5f;
    g_gfxTerrainLodCurve_Metropolis[9] = farDistance * farSlope;
    g_gfxTerrainLodCurve_Metropolis[12] = nearDistance * nearSlope * -0.5f;
    g_gfxTerrainLodCurve_Metropolis[13] = middleDistance * nearSlope;
}
