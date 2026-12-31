/* shelf-compile-profile: g8_opt_stack_ps2eeas */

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

extern void *g_effect109dGroupList[8];
   /* 0x2495c0 */
extern int g_viewCameraIndex;
            /* 0x241298 */
extern int g_splitScreenLast;
            /* 0x242a94 */
extern unsigned char g_actorColorTable[];


/* effectActorShowTargetingPopup  26 instructions
 * contract : (unsigned char *moby, int usePositiveMessage) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE MESSAGE PAIR IS 0x8c4 / 0x8ca -- SIX APART, NOT ADJACENT
 *
 * `usePositiveMessage` selects between them. Most paired message ids in this project differ by
 * one (`0x1411`/`0x1412` in the flag code); these differ by six, so the intervening five ids
 * belong to something else.
 *
 * ## IT ONLY FIRES FOR THE VIEWED PLAYER, AND ADDRESSES THE POPUP TWO WAYS
 *
 * The owner's camera slot (`+0x24c9`) must equal `g_viewCameraIndex` -- the fifth confirmation
 * that `0x241298` is a camera index, not a count (see the batch-105 correction). Then:
 *
 *     single screen : uiShowPopupMessage(id, 4, 0)
 *     split screen  : uiShowPopupMessage(id, 4, playerIndex)
 *
 * so the local index is passed as literal zero when there is one viewport, even though the
 * value is already in hand.
 *
 * ## It always returns 0
 *
 * The return is a constant; no caller can distinguish "shown" from "suppressed".
 */
int effectActorShowTargetingPopup_Metropolis(unsigned char *moby, int usePositiveMessage)
{
    unsigned char *owner;
    unsigned int playerIndex;
    int messageId = 0x8CA;

    if (usePositiveMessage != 0) {
        messageId = 0x8C4;
    }

    owner = *(unsigned char **)(moby + MOBY_COLL_DATA);
    if (owner == 0) {
        return 0;
    }
    playerIndex = owner[P_CAMERA_SLOT];
    if (playerIndex != (unsigned int)g_viewCameraIndex) {
        return 0;
    }
    if (g_splitScreenLast == 0) {
        uiShowPopupMessage_Metropolis(messageId, 4, 0);
    } else {
        uiShowPopupMessage_Metropolis(messageId, 4, playerIndex);
    }
    return 0;
}