/* Scalar overlay-shape setup helpers (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float g_gfxOverlayShapeDirection_Metropolis[4];                  /* 0x248f20 */
extern float g_gfxOverlayShapeBasis_Metropolis[4];                      /* 0x248f30 */
extern float g_gfxOverlayShapeScaledDirection_Metropolis[4];            /* 0x248f40 */
extern void vecAbs_Metropolis(float *out, const float *in);             /* 0x451f00 */
extern void vecScale_Metropolis(float scale, float *out, const float *in); /* 0x451f48 */
extern void vecCross_Metropolis(float *out, const float *a, const float *b); /* 0x451fd8 */
extern void vecNormalizeToLength_Metropolis(float length, float *out, const float *in); /* 0x4521a0 */
extern void gfxBuildOverlayRadialShapeVertices_Metropolis(void *record);
extern void gfxBuildOverlayOrientedShapeVertices_Metropolis(void *record);

typedef struct GfxOverlayQword { unsigned int word[4]; } GfxOverlayQword;

/* gfxOverlayBuildShapeBasisFromVector  68 instructions
 * contract : (scale,direction) -> void; publishes direction/scaled direction and builds a normalized perpendicular basis
 * confidence: high -- absolute-value helper, all comparison arms/permutations, cross order, and normalization are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : NaNs follow the retail ordered-comparison fallthrough; the input pointer is unchecked
 */
void gfxOverlayBuildShapeBasisFromVector_Metropolis(float scale, const float *direction)
{
    float magnitude[4];

    *(GfxOverlayQword *)g_gfxOverlayShapeDirection_Metropolis =
        *(const GfxOverlayQword *)direction;
    vecAbs_Metropolis(magnitude, direction);
    vecScale_Metropolis(scale, g_gfxOverlayShapeScaledDirection_Metropolis,
                        g_gfxOverlayShapeDirection_Metropolis);

    if (magnitude[0] < magnitude[1] && magnitude[0] < magnitude[2]) {
        g_gfxOverlayShapeBasis_Metropolis[0] = magnitude[0];
        g_gfxOverlayShapeBasis_Metropolis[1] = magnitude[2];
        g_gfxOverlayShapeBasis_Metropolis[2] = magnitude[1];
    } else if (!(magnitude[0] < magnitude[1]) && magnitude[1] < magnitude[2]) {
        g_gfxOverlayShapeBasis_Metropolis[0] = magnitude[2];
        g_gfxOverlayShapeBasis_Metropolis[1] = magnitude[1];
        g_gfxOverlayShapeBasis_Metropolis[2] = magnitude[0];
    } else {
        g_gfxOverlayShapeBasis_Metropolis[0] = magnitude[1];
        g_gfxOverlayShapeBasis_Metropolis[1] = magnitude[0];
        g_gfxOverlayShapeBasis_Metropolis[2] = magnitude[2];
    }

    vecCross_Metropolis(g_gfxOverlayShapeBasis_Metropolis,
                        g_gfxOverlayShapeBasis_Metropolis,
                        g_gfxOverlayShapeDirection_Metropolis);
    vecNormalizeToLength_Metropolis(1.0f, g_gfxOverlayShapeBasis_Metropolis,
                                    g_gfxOverlayShapeBasis_Metropolis);
}

/* gfxOverlayBuildShapeRecordVertices  21 instructions
 * contract : (record) -> next record; dispatches type zero/one to radial/oriented builders and advances by its encoded size
 * confidence: high -- signed halfword tests, call targets, 0x20/0x30 advances, and unchanged default return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two builders are architectural VU/COP2 declines; unknown types are silently left in place
 */
void *gfxOverlayBuildShapeRecordVertices_Metropolis(void *record)
{
    short type = *(short *)record;
    if (type == 0) {
        gfxBuildOverlayRadialShapeVertices_Metropolis(record);
        return (unsigned char *)record + 0x20;
    }
    if (type == 1) {
        gfxBuildOverlayOrientedShapeVertices_Metropolis(record);
        return (unsigned char *)record + 0x30;
    }
    return record;
}
