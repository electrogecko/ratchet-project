/* shelf-compile-profile: opt_stack */
/* Subsystem: effects | Shelf: effectMotionTransformVectorToMobyLocal */

/* Owner/target lists, actor colour and popup helpers, sibling fixups
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void matrixTranspose3x3To4x4_Metropolis(void *dst, const void *src);
extern void vecTransformByMatrix3_Metropolis(float *dst, const float *src, const void *m);
extern void uiShowPopupMessage_Metropolis(int id, int a, unsigned int localIndex);
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int seq, int a, int b);
extern void mobySetPackedColorRgb_Metropolis(void *moby, unsigned int color);
extern void mobyColorPulseQueuePushDefault_Metropolis(void);
extern int family2ObjectFindDeferredCreateSlotByUid_Metropolis(int uid);
extern int family2ObjectNextDeferredCreateSlotObject_Metropolis(int slot, int *cursor);

extern void *effectChildList_Metropolis[16];
extern void *g_effect109dGroupList[8];   /* 0x2495c0 */
extern int g_viewCameraIndex;            /* 0x241298 */
extern int g_splitScreenLast;            /* 0x242a94 */
extern unsigned char g_actorColorTable[];/* 0x246f10, three bytes per selector */

#define MOBY_STATE     0x0020
#define MOBY_PVAR      0x0068
#define MOBY_COLL_DATA 0x0090
#define MOBY_OCLASS    0x00AA
#define MOBY_PCLASS    0x00B0
#define MOBY_ANIM_SEQ  0x0032
#define MOBY_RMTX      0x00C0

#define P_CAMERA_SLOT  0x24C9

#define PV_OWNER_HANDLE   0x0004
#define PV_TARGET_COUNT   0x000C
#define PV_TARGET_ARRAY   0x0010
#define PV_QUEUED_COUNT   0x0000
#define PV_QUEUED_ORDER   0x0008
#define PV_PAIRED_109E    0x0010

/* effectMotionTransformVectorToMobyLocal  25 instructions
 * contract : (unsigned char *moby, float *out, const float *v, void *matrix) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## A NON-NULL MATRIX ARGUMENT SKIPS THE TRANSPOSE ENTIRELY
 *
 * With `matrix == 0` it transposes the moby's 3x3 rotation at `+0xc0` into a 4x4 scratch and
 * transforms through that; otherwise it transforms through the caller's matrix directly and
 * **the moby is not read at all**.
 *
 * So the same function is either "to this moby's local space" or "by this arbitrary matrix",
 * chosen by an argument. Its two wrappers -- `effectMotionGetLocalZComponent` and
 * `effectMotionGetMobyLocalVectorYaw` (batches 109, 110) -- both forward whatever they were
 * given, so the choice belongs to *their* callers.
 *
 * ## The transpose is what makes it "to local"
 *
 * A rotation matrix's transpose is its inverse, so transposing before transforming converts
 * world to local. The 64-byte scratch holds a 4x4 built from a 3x3.
 */

/* effectMotionTransformVectorToMobyLocal  25 instructions
 * contract : (unsigned char *moby, float *out, const float *v, void *matrix) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## A NON-NULL MATRIX ARGUMENT SKIPS THE TRANSPOSE ENTIRELY
 *
 * With `matrix == 0` it transposes the moby's 3x3 rotation at `+0xc0` into a 4x4 scratch and
 * transforms through that; otherwise it transforms through the caller's matrix directly and
 * **the moby is not read at all**.
 *
 * So the same function is either "to this moby's local space" or "by this arbitrary matrix",
 * chosen by an argument. Its two wrappers -- `effectMotionGetLocalZComponent` and
 * `effectMotionGetMobyLocalVectorYaw` (batches 109, 110) -- both forward whatever they were
 * given, so the choice belongs to *their* callers.
 *
 * ## The transpose is what makes it "to local"
 *
 * A rotation matrix's transpose is its inverse, so transposing before transforming converts
 * world to local. The 64-byte scratch holds a 4x4 built from a 3x3.
 */
void effectMotionTransformVectorToMobyLocal_Metropolis(unsigned char *moby, float *out,
                                                       const float *v, void *matrix)
{
    unsigned char scratch[64];

    if (matrix == 0) {
        matrixTranspose3x3To4x4_Metropolis(scratch, moby + MOBY_RMTX);
        vecTransformByMatrix3_Metropolis(out, v, scratch);
    } else {
        vecTransformByMatrix3_Metropolis(out, v, matrix);
    }
}