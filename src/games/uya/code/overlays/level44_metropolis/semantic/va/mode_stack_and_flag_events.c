/* Game-mode change stack, flag guber events, collision hotspot query
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *guberEventCreateForMoby_Metropolis(void *moby, int kind, int a, int priority);
extern void guberEventWriteBytes_Metropolis(void *event, const void *src, int bytes);
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);

extern int g_modeCooldown;        /* 0x243558 */
extern int g_modeChangeDelay;     /* 0x24355c */
extern int g_modeStackDepth;      /* 0x243568 */
extern int g_modeStack[];         /* 0x2487b0 */
extern int g_pendingMode;         /* 0x242a90 */
extern int g_modeChangeArgA;      /* 0x243560 */
extern int g_modeChangeArgB;      /* 0x243564 */
extern int g_modeChangeFlag;      /* 0x24356c */
extern unsigned int g_collHotspot;/* 0x25ba1c */

#define MOBY_POSITION 0x0010
#define MOBY_PVAR     0x0068
#define PVAR_BASE_POS 0x0000
#define PVAR_HOLDER   0x0010

#define MODE_NONE (-2)

/* vaModeSetPostChangeCooldown  2 instructions
 * contract : (int frames) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A store and a `jr`. Two of these exist back to back at `0x484440` and `0x484468`, writing
 * adjacent globals; they are separate functions rather than one taking a selector.
 */
void vaModeSetPostChangeCooldown_Metropolis(int frames)
{
    g_modeCooldown = frames;
}

/* vaModeSetPendingChangeDelay  2 instructions
 * contract : (int frames) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
void vaModeSetPendingChangeDelay_Metropolis(int frames)
{
    g_modeChangeDelay = frames;
}

/* vaModeTickPostChangeCooldown  7 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Decrement-and-clamp with no return. Unlike the `vaFastDecTime` family it reports nothing,
 * so a caller cannot see the edge -- it has to compare the global itself.
 */
void vaModeTickPostChangeCooldown_Metropolis(void)
{
    g_modeCooldown--;
    if (g_modeCooldown < 0) {
        g_modeCooldown = 0;
    }
}

/* vaModePeekStackedMode  11 instructions
 * contract : (void) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Reads the top of the mode stack without popping. An empty stack returns `-2`, the same
 * sentinel `g_pendingMode` uses for "no change pending" -- so the two values are
 * interchangeable by design and a peek result can be assigned straight through.
 */
int vaModePeekStackedMode_Metropolis(void)
{
    if (g_modeStackDepth == 0) {
        return MODE_NONE;
    }
    return g_modeStack[g_modeStackDepth - 1];
}

/* vaModePopStackedChange  25 instructions
 * contract : (int argA, int argB) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE RETURN IS "DID NOTHING", NOT "SUCCEEDED"
 *
 * `return bVar2 || bVar1` -- true when the stack was empty *or* a change was already
 * pending. So a successful pop returns **0**. Reading it as a success flag inverts the
 * meaning.
 *
 * ## Both conditions are evaluated before either is tested
 *
 * `bVar1` and `bVar2` are computed up front and the guard is `if (!bVar2 && !bVar1)`. No
 * short circuit -- the emitted code reads both globals unconditionally, which matters
 * because the body then writes one of them.
 */
int vaModePopStackedChange_Metropolis(int argA, int argB)
{
    int pending = (g_pendingMode != MODE_NONE);
    int empty = (g_modeStackDepth == 0);

    if (!empty && !pending) {
        g_modeStackDepth--;
        g_pendingMode = g_modeStack[g_modeStackDepth];
        g_modeChangeFlag = 0;
        g_modeChangeArgA = argA;
        g_modeChangeArgB = argB;
    }
    return empty || pending;
}

/* vaFlagQueueDropPositionEvent  16 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Kind 2, priority 0xfa, and a **sixteen-byte** payload -- the whole position quad including
 * its `w`. Every other event in the codebase ships either four bytes or a pair of halfwords;
 * this is the only one that puts a full vector on the wire.
 */
void vaFlagQueueDropPositionEvent_Metropolis(unsigned char *moby)
{
    void *event = guberEventCreateForMoby_Metropolis(moby, 2, 0, 0xFA);

    guberEventWriteBytes_Metropolis(event, moby + MOBY_POSITION, 0x10);
}

/* vaFlagQueuePickupEvent  17 instructions
 * contract : (void *moby, int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Kind 0 with a four-byte index, structurally identical to
 * `weaponRewardQueueClaimEvent`. Third family to use kind 0 for "someone took it".
 */
void vaFlagQueuePickupEvent_Metropolis(void *moby, int playerIndex)
{
    void *event;
    int payload[4];

    event = guberEventCreateForMoby_Metropolis(moby, 0, 0, 0xFA);
    payload[0] = playerIndex;
    guberEventWriteBytes_Metropolis(event, payload, 4);
}

/* vaFlagQueueReturnEvent  28 instructions
 * contract : (void *moby, unsigned char mode, unsigned char who) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE ONLY EVENT IN THE OVERLAY WITH PRIORITY 0
 *
 * Every other `guberEventCreateForMoby` call site passes `0xfa`. The flag return passes
 * **0**, so it is ordered ahead of all of them. A flag returning to base pre-empts pickups,
 * claims and cleanups queued in the same frame.
 *
 * ## Two bytes through one stack slot, two writer calls
 *
 * The same shape as `weaponRewardQueueMaskEvent` -- and for the same reason, the slot is
 * reused, so the calls cannot be merged.
 */
void vaFlagQueueReturnEvent_Metropolis(void *moby, unsigned char mode, unsigned char who)
{
    void *event;
    unsigned char payload[16];

    event = guberEventCreateForMoby_Metropolis(moby, 1, 0, 0);
    payload[0] = mode;
    guberEventWriteBytes_Metropolis(event, payload, 1);
    payload[0] = who;
    guberEventWriteBytes_Metropolis(event, payload, 1);
}

/* vaFlagIsAtBase  22 instructions
 * contract : (unsigned char *moby) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## TWO CONDITIONS: UNHELD, AND WITHIN TWO UNITS OF ITS BASE
 *
 * `pvar->+0x10 == -1` is the "no holder" sentinel, and the pvar's first quad is the base
 * position. Squared distance under 4.0 -- so two units, the same radius
 * `weaponPickupDamageOrProximityCallback` uses for a take.
 *
 * ## The pvar pointer is loaded once and used as both a field base and a vector argument
 *
 * `$5 = moby->pVar` is set before the holder check and is still live as the second argument
 * to `vecDistanceSquared`. Ghidra renders the holder read as `moby->pVar[1][0] == -NAN`;
 * that is `0xffffffff` reinterpreted as a float, not a real NaN comparison.
 */
int vaFlagIsAtBase_Metropolis(unsigned char *moby)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);

    if (*(int *)(pvar + PVAR_HOLDER) != -1) {
        return 0;
    }
    return vecDistanceSquared_Metropolis((const float *)(moby + MOBY_POSITION),
                                         (const float *)(pvar + PVAR_BASE_POS)) < 4.0f;
}

/* vaCollHotspot  12 instructions
 * contract : (void) -> unsigned int
 * confidence: high
 * matchable: NO -- mechanical retail classes: trapping-arithmetic:addi; evidence: Trapping arithmetic — NO
 * risks    : none
 *
 * ## TWO REJECTIONS FOR ONE FIELD: NEGATIVE, AND ALL-ONES IN THE LOW FIVE BITS
 *
 * The hotspot id is the low five bits of a global the collision code writes. `0x1f` is the
 * "none" value *within* those bits, and a negative word is rejected separately -- so the
 * global carries a validity flag in its sign as well as a sentinel in its payload. Both
 * paths return `0xffffffff`.
 *
 * The masked value is computed twice: once for the `!= 0x1f` test and again for the return.
 */
unsigned int vaCollHotspot_Metropolis(void)
{
    if ((int)g_collHotspot >= 0 && (g_collHotspot & 0x1F) != 0x1F) {
        return g_collHotspot & 0x1F;
    }
    return 0xFFFFFFFF;
}

/* vaCollExtraMobysSphereFix  4 instructions
 * contract : (float radius, const float *center, void *outCursor) -> int
 * confidence: high
 * matchable: NO -- hand-written assembly
 * risks    : none
 *
 * ## A HAND-WRITTEN TAIL-JUMP THUNK, NOT A FUNCTION
 *
 *     lw     $24, 324($28)
 *     pcpyld $23, $23, $0
 *     j      0x4451c8
 *     nop
 *
 * Four instructions: load a gp-relative pointer into `$24`, clear the low half of `$23` with
 * an MMI `pcpyld`, and jump -- no `jal`, no frame, so the target returns directly to this
 * function's caller. The two register writes are the extra arguments the shared routine
 * expects.
 *
 * The target at `0x4451c8` is a VU macro-mode collision loop and is a genuine decline.
 * Ghidra attributes that whole loop to this symbol, which is why its export shows hundreds
 * of lines here; the function itself is sixteen bytes.
 */
int vaCollExtraMobysSphereFix_Metropolis(float radius, const float *center, void *outCursor)
{
    /* tail-jumps to the shared VU collision routine with two registers pre-loaded */
    extern int collExtraMobysSphereShared_Metropolis(float, const float *, void *);
    return collExtraMobysSphereShared_Metropolis(radius, center, outCursor);
}
