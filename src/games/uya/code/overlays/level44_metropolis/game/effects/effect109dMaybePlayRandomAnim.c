/* shelf-compile-profile: g8_opt_stack */

/* Actor class-callback registry, effect-tex state template, ground damp, packet queue
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int randomIntMod_Metropolis(int modulus);
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int seq, int a, int b);
extern void dampFloatTowardTargetWithSnap_Metropolis(float target, float rate, void *cur,
                                                     void *snap);
extern int effect109dProbeAdjustedGroundPoint_Metropolis(unsigned char *moby,
                                                         const float *point);
extern int *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int family2ObjectBuildPacketHeader_Metropolis(int type, int uid, int deadline,
                                                     int recipient);
extern void effectMultiTargetLinkDrawSlot_Metropolis(void *slot, unsigned int arg);

extern int family2ObjectClassCallbackTable_Metropolis[];   /* 0x3380b0, 16 bytes/entry */
extern int g_matchClockLimit;        /* 0x1a5f78 */
extern int g_109dAnimChoiceCount;    /* 0x246f8c */
extern float g_109dGroundDampRate;   /* 0x246fe0 */

#define MOBY_POSITION 0x0010
#define MOBY_HEIGHT   0x0018
#define MOBY_FLAGS_60 0x0060
#define MOBY_PVAR     0x0068
#define MOBY_SUBSTATE 0x0042

#define PV_GROUND_TARGET 0x02E8
#define PV_GROUND_SNAP   0x0268
#define PV_TYPE4_PAYLOAD 0x0010
#define PV_LINK_COUNT    0x02A4
#define PV_LINK_ARG      0x02A0
#define PV_SLOT_ACTIVE   0x00C0
#define LINK_SLOT_STRIDE 0x00E0

#define CALLBACK_SLOTS 10

/* effect109dMaybePlayRandomAnim  33 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE RANDOM BOUND IS A GLOBAL MINUS ONE
 *
 * `randomIntMod(g_109dAnimChoiceCount - 1)` -- so with the global at *n* the draw covers
 * `0..n-2` and the "play the special animation" branch (`== 0`) fires with probability
 * `1/(n-1)`. A global of 1 gives `randomIntMod(0)`, which is a division by zero.
 *
 * ## THE TWO ARMS BLEND TO DIFFERENT SEQUENCES WITH THE SAME TIMING
 *
 * Sequence 1 on the lucky draw, sequence 0 otherwise -- but the second arm is additionally
 * guarded by `substate != 0`, so a moby already in substate 0 does nothing at all rather than
 * re-blending to 0.
 *
 * Both use blend mode 0 over `0x14` ticks.
 *
 * ## The gate is a substate bound and a flag bit
 *
 * `substate < 2 && (flags & 2)`. The substate is read as an unsigned byte, so `0xff` fails.
 */

extern void effect109dDampVerticalGroundOffset_Metropolis(unsigned char *moby);
extern void effectOClass0ea7InitEffectTexState_Metropolis(unsigned char *texState);
extern int effectActorRegisterOClassCallbacks_Metropolis(int oClass, void *update, void *deferred, void *createFromEvent);
extern void effectActorQueueType4PayloadEvent_Metropolis(int actorUid, int recipient, unsigned char *moby);
extern void effectMultiTargetLinkDeferredDraw_Metropolis(unsigned char *moby);

void effect109dMaybePlayRandomAnim_Metropolis(unsigned char *moby)
{
    if (moby[MOBY_SUBSTATE] >= 2) {
        return;
    }
    if ((moby[MOBY_FLAGS_60] & 2) == 0) {
        return;
    }
    if (randomIntMod_Metropolis(g_109dAnimChoiceCount - 1) == 0) {
        mobyAnimBlendToSequence_Metropolis(moby, 1, 0, 0x14);
    } else if (moby[MOBY_SUBSTATE] != 0) {
        mobyAnimBlendToSequence_Metropolis(moby, 0, 0, 0x14);
    }
}
