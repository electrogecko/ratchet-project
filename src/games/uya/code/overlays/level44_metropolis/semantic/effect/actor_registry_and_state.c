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

/* effect109dDampVerticalGroundOffset  34 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT DAMPS FIRST AND ROLLS BACK IF THE PROBE FINDS NOTHING
 *
 *     saved = moby->+0x18;
 *     dampFloatTowardTargetWithSnap(...);
 *     if (!effect109dProbeAdjustedGroundPoint(moby, moby->position)) moby->+0x18 = saved;
 *
 * So the height is moved optimistically and reverted when the collision probe misses. The
 * probe reads `moby->position`, which the damp has **already modified** -- the damp writes
 * `+0x18`, which is the z of the position quad at `+0x10`.
 *
 * That ordering is the whole point: the probe tests where the moby *would* be.
 *
 * ## THIS IS WHAT PROVED THE PROBE RETURNS A VALUE
 *
 * Ghidra types `effect109dProbeAdjustedGroundPoint` as `void` (batch 110 followed it); here
 * the result is assigned and branched on. The probe's tail is `sltiu $2, $2, 1` after
 * `vaCollsphereFix`, so it returns **true when nothing was hit**. Batch 110's file is
 * corrected.
 *
 * ## The damp rate carries the 1/3600 factor
 *
 * `g_109dGroundDampRate * 0.00027777778` -- the same conversion
 * `vaPartType63SpawnDampedVelocity` and `vaPartType5bSpawnColorMoveFall` apply (batches 87,
 * 91).
 */
void effect109dDampVerticalGroundOffset_Metropolis(unsigned char *moby)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned int saved = *(unsigned int *)(moby + MOBY_HEIGHT);

    dampFloatTowardTargetWithSnap_Metropolis(
        *(float *)(pvar + PV_GROUND_TARGET),
        g_109dGroundDampRate * 0.00027777778f,
        moby + MOBY_HEIGHT, pvar + PV_GROUND_SNAP);

    if (!effect109dProbeAdjustedGroundPoint_Metropolis(
            moby, (const float *)(moby + MOBY_POSITION))) {
        *(unsigned int *)(moby + MOBY_HEIGHT) = saved;
    }
}

/* effectOClass0ea7InitEffectTexState  34 instructions
 * contract : (unsigned char *texState) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT IS THE SAME PACKET `vaSetupEffectTex` FILLS -- THE CONSTANT PROVES IT
 *
 * `*(long long *)(texState + 0x80) = 0xff9000000260` is the identical literal
 * `vaSetupEffectTex` writes to its `+0x80` (batch 78), and `+0x70` is zeroed in both. So this
 * initialises the template and `vaSetupEffectTex` fills in the texture register and clamp
 * fields later.
 *
 * ## THE FIRST 0x40 BYTES ARE FOUR QUADS OF +/-1 AND 0 -- A UNIT QUAD
 *
 *     row 0: ( 0, -1, -1,  1)
 *     row 1: ( 0, -1,  1,  1)
 *     row 2: ( 0,  1, -1,  1)
 *     row 3: ( 0,  1,  1,  1)
 *
 * Four corners of a unit square in the y/z plane with x zero and w one. The next block
 * (`+0x50`..`+0x6c`) is `(0,0,1,0)` then `(0,1,1,1)` -- a partial identity.
 *
 * ## THE 27 STORES ARE IN A SCRAMBLED ORDER
 *
 * `0x3c`, `0x80`, `0x14`, `0x70`, `0x50`... then a run of `0x08`, `0x18`, `0x28`, `0x38`
 * (column 2 of every row), then `0x04`, `0x24`, `0x34`, then `0x00`, `0x10`, `0x20`, `0x30`,
 * then `0x0c`, `0x1c`, `0x2c`.
 *
 * The compiler grouped stores by **value**, not by address: every `0x3f800000` together, every
 * `0xbf800000` together, every zero together -- so each run reuses one loaded immediate. The
 * same optimisation shape as the particle dispatch table's `lui` grouping (batch 99).
 *
 * Reordering into address order changes the emitted code.
 */
void effectOClass0ea7InitEffectTexState_Metropolis(unsigned char *texState)
{
    *(unsigned int *)(texState + 0x3C) = 0x3F800000;
    *(long long *)(texState + 0x80) = 0xFF9000000260LL;
    *(unsigned int *)(texState + 0x14) = 0xBF800000;
    *(long long *)(texState + 0x70) = 0;
    *(unsigned int *)(texState + 0x50) = 0;
    *(unsigned int *)(texState + 0x54) = 0;
    *(unsigned int *)(texState + 0x58) = 0x3F800000;
    *(unsigned int *)(texState + 0x5C) = 0;
    *(unsigned int *)(texState + 0x60) = 0;
    *(unsigned int *)(texState + 0x64) = 0x3F800000;
    *(unsigned int *)(texState + 0x68) = 0x3F800000;
    *(unsigned int *)(texState + 0x6C) = 0x3F800000;
    *(unsigned int *)(texState + 0x08) = 0xBF800000;
    *(unsigned int *)(texState + 0x18) = 0x3F800000;
    *(unsigned int *)(texState + 0x28) = 0xBF800000;
    *(unsigned int *)(texState + 0x38) = 0x3F800000;
    *(unsigned int *)(texState + 0x04) = 0xBF800000;
    *(unsigned int *)(texState + 0x24) = 0x3F800000;
    *(unsigned int *)(texState + 0x34) = 0x3F800000;
    *(unsigned int *)(texState + 0x00) = 0;
    *(unsigned int *)(texState + 0x10) = 0;
    *(unsigned int *)(texState + 0x20) = 0;
    *(unsigned int *)(texState + 0x30) = 0;
    *(unsigned int *)(texState + 0x0C) = 0x3F800000;
    *(unsigned int *)(texState + 0x1C) = 0x3F800000;
    *(unsigned int *)(texState + 0x2C) = 0x3F800000;
}

/* effectActorRegisterOClassCallbacks  36 instructions
 * contract : (int oClass, void *update, void *deferred, void *createFromEvent) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THREE RETURN VALUES, AND SUCCESS IS 1
 *
 *      2  already registered -- returns immediately, nothing written
 *      1  registered into a free slot
 *     -1  table full
 *
 * The duplicate check and the free-slot search share **one pass**: the loop remembers the
 * first empty index in `iVar3` while still scanning for a match, so a duplicate found after an
 * empty slot still wins.
 *
 * ## THE FREE-SLOT LATCH IS WRITTEN IN A ROUNDABOUT WAY
 *
 *     iVar1 = iVar2;                    -- candidate = current index
 *     if (*piVar4 != 0) iVar1 = iVar3;  -- occupied: keep whatever we had
 *     ...
 *     if (iVar3 == -1) iVar3 = iVar1;   -- latch only while still unset
 *
 * Three assignments to express "remember the first empty index". A `movn`-friendly shape --
 * the compiler avoided a branch inside the loop.
 *
 * ## FOUR PARALLEL ARRAYS AT A 16-BYTE STRIDE, ONLY ONE NAMED
 *
 * The oclass goes to `family2ObjectClassCallbackTable_Metropolis[i * 4]`; the three callbacks
 * go to bare literals `0x3380b4`, `0x3380b8`, `0x3380bc` -- i.e. `+4`, `+8`, `+12` of the same
 * entry. One struct addressed as four arrays.
 *
 * ## Ten slots, and the bound is checked after the increment
 *
 * The same increment-before-test idiom as the three scans in batches 109-110.
 */
int effectActorRegisterOClassCallbacks_Metropolis(int oClass, void *update, void *deferred,
                                                  void *createFromEvent)
{
    int *entry = family2ObjectClassCallbackTable_Metropolis;
    int freeSlot = -1;
    int candidate;
    int i = 0;
    int base;

    do {
        if (*entry == oClass) {
            return 2;
        }
        candidate = i;
        if (*entry != 0) {
            candidate = freeSlot;
        }
        i++;
        if (freeSlot == -1) {
            freeSlot = candidate;
        }
        entry += 4;
    } while (i < CALLBACK_SLOTS);

    if (freeSlot == -1) {
        return -1;
    }
    base = freeSlot * 0x10;
    family2ObjectClassCallbackTable_Metropolis[freeSlot * 4] = oClass;
    *(void **)(base + 0x3380BC) = createFromEvent;
    *(void **)(base + 0x3380B8) = deferred;
    *(void **)(base + 0x3380B4) = update;
    return 1;
}

/* effectActorQueueType4PayloadEvent  33 instructions
 * contract : (int actorUid, int recipient, unsigned char *moby) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the final cursor arithmetic is transcribed as emitted; its intent is not
 *            established
 *
 * ## THE DEADLINE IS THE MATCH CLOCK PLUS 500
 *
 * `family2ObjectBuildPacketHeader(4, uid, g_matchClockLimit + 500, recipient)` -- so a type-4
 * event expires 500 ticks out. The same `0x1a5f78` clock the flag and pickup timers use.
 *
 * ## THE CURSOR UPDATE IS WRITTEN AS AN IDENTITY PLUS A CONSTANT
 *
 *     *packet = (int)packet + headerLen + (4 - (int)packet);
 *
 * The two `(int)packet` terms cancel, leaving `headerLen + 4`. The compiler emitted the
 * cancelling pair rather than folding it -- so the packet's first word gets the payload end
 * offset, and the expression must be reproduced with both terms.
 *
 * ## A failed allocation is silent
 *
 * `if (packet != 0)` guards everything; there is no else and no return value, so the caller
 * cannot tell a dropped event from a sent one.
 */
void effectActorQueueType4PayloadEvent_Metropolis(int actorUid, int recipient,
                                                  unsigned char *moby)
{
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    int *packet;
    int headerLen;

    packet = family2ObjectAllocOutgoingPacket_Metropolis();
    if (packet == 0) {
        return;
    }
    headerLen = family2ObjectBuildPacketHeader_Metropolis(
        4, actorUid, g_matchClockLimit + 500, recipient);

    *(int *)((int)packet + headerLen) = *(int *)(pvars + PV_TYPE4_PAYLOAD);
    *packet = (int)packet + headerLen + (4 - (int)packet);
}

/* effectMultiTargetLinkDeferredDraw  33 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Walks a link array at a **0xe0 stride** and draws every slot whose `+0xc0` is positive.
 *
 * ## THE COUNT IS RE-READ ON BOTH ARMS OF THE `if`
 *
 * Whether or not a slot is drawn, `pvars->+0x2a4` is reloaded into the loop bound before the
 * increment. Two loads of the same field per iteration, one per arm -- the same shape as
 * `effect109dRenumberQueuedChildSlots` (batch 111).
 *
 * So a draw callback that changed the count would be observed immediately.
 *
 * ## The first slot is the pvar base itself
 *
 * `pvVar2 = pvVar1` before the loop, so slot 0 starts at `+0x00` of the pvar and the array is
 * the pvar's own body rather than a field within it.
 */
void effectMultiTargetLinkDeferredDraw_Metropolis(unsigned char *moby)
{
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *slot = pvars;
    int count = *(int *)(pvars + PV_LINK_COUNT);
    int i = 0;

    if (count <= 0) {
        return;
    }
    do {
        if (*(int *)(slot + PV_SLOT_ACTIVE) > 0) {
            effectMultiTargetLinkDrawSlot_Metropolis(
                slot, *(unsigned int *)(pvars + PV_LINK_ARG));
        }
        count = *(int *)(pvars + PV_LINK_COUNT);
        i++;
        slot += LINK_SLOT_STRIDE;
    } while (i < count);
}
