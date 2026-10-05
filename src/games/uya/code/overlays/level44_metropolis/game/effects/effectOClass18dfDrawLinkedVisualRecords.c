/* shelf-compile-profile: opt_stack */
/* Subsystem: effects | Shelf: effectOClass18dfDrawLinkedVisualRecords */

/* OClass 18df billboard drawing and its 18e1 animation child
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float angleAddWrapPi_Metropolis(float angle, float delta);                 /* 0x452f08 */
extern float vaFastCosf_Metropolis(float angle);                                  /* 0x4524a8 */
extern unsigned int vaColorLerpFunc_Metropolis(unsigned int a, unsigned int b,
                                                float t);                           /* 0x453028 */
extern float randomFloatRange_Metropolis(float lo, float hi);                     /* 0x474788 */
extern void vaDrawBillboardQuad_Metropolis(const float *position, int texture,
                                            unsigned int color, int flags,
                                            float scale, float rotation, float z); /* 0x4506e8 */
extern void effectOClass18dfUpdateVisualRecordSegments_Metropolis(
    void *moby, void *record);                                                     /* 0x3cc1a8 */
extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);              /* 0x46a400 */
extern void mobySetColorRgb_Metropolis(void *moby, int r, int g, int b);          /* 0x46c8c0 */
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint,
                                                  float *out);                     /* 0x46bb60 */
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int sequence,
                                                int a, int b);                     /* 0x474e40 */
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);             /* 0x46d628 */
extern void mobyRefreshTransformBoundsOnly_Metropolis(void *moby);                /* 0x46d7c8 */
extern void vaMobyDeleteFunc_Metropolis(void *moby);                              /* 0x46a7b0 */

extern float g_effect18dfDrawPhase;              /* 0x246aec */
extern float g_effect18dfBillboardPosition[4];   /* 0x249770 */
extern unsigned char g_effect18dfVisualRecords[]; /* 0x386640, 3 * 0xa0 */

typedef struct Vec4 { float x, y, z, w; } Vec4;

#define MOBY_POSITION     0x0010
#define MOBY_STATE        0x0020
#define MOBY_SCALE        0x002C
#define MOBY_UPDATE_DIST  0x0030
#define MOBY_DRAWN        0x0031
#define MOBY_DRAW_DIST    0x0032
#define MOBY_MODE_BITS    0x0034
#define MOBY_ANIM_SEQ     0x0043
#define MOBY_ANIM_SPEED   0x0048
#define MOBY_ANIM_FLAGS   0x0060
#define MOBY_PVAR         0x0068
#define MOBY_ROT_MATRIX   0x00C0
#define MOBY_OCLASS       0x00AA

void effectOClass18dfDrawLinkedVisualRecords_Metropolis(void *moby);

/* effectOClass18dfDrawCallback  436 bytes / 109 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE PHASE STEP AND BILLBOARD ROTATIONS ARE HIDDEN FLOAT ARGUMENTS
 *
 * Phase advances by exactly 0.125 through `$f13`. Ghidra loses that lane and also loses the
 * rotation/depth floats from all three billboard calls. The cosine is remapped to `0..1`; it
 * drives three sizes and two alpha lerps. Linked records draw first, then the three global quads.
 */

/* effectOClass18dfDrawLinkedVisualRecords  368 bytes / 92 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : record field meanings beyond owner/disabled are owned by VU decline callees
 *
 * Exactly three 0xa0-byte records are visited. A matching owner always runs the VU segment
 * updater; drawing follows only when record `+0x94` is zero. Each of three sizes is independently
 * randomized and multiplied by five. Hidden upper bounds are 0.25, 0.125, and 0.35.
 */
void effectOClass18dfDrawLinkedVisualRecords_Metropolis(void *moby)
{
    int i;
    for (i = 0; i < 3; i++) {
        unsigned char *record = g_effect18dfVisualRecords + i * 0xA0;
        if (*(void **)(record + 0x8C) == moby) {
            effectOClass18dfUpdateVisualRecordSegments_Metropolis(moby, record);
            if (*(int *)(record + 0x94) == 0) {
                vaDrawBillboardQuad_Metropolis((float *)(record + 0x30), 0x31,
                    0x3F007F00, 1, randomFloatRange_Metropolis(0.125f, 0.25f) * 5.0f,
                    1.25f, 0.0f);
                vaDrawBillboardQuad_Metropolis((float *)(record + 0x30), 0x31,
                    0x5F7F7F7F, 1, randomFloatRange_Metropolis(0.0625f, 0.125f) * 5.0f,
                    1.24f, 0.0f);
                vaDrawBillboardQuad_Metropolis((float *)(record + 0x30), 0x0B,
                    0x10003F00, 1, randomFloatRange_Metropolis(0.15f, 0.35f) * 5.0f,
                    1.23f, 0.0f);
            }
        }
    }
}