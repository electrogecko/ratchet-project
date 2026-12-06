/* Player small accessors and predicates (Task 13, semantic reconstruction -- not
 * linked).
 *
 * Batched together because each is under 128 bytes and none of them is interesting
 * alone. What they are collectively worth is the field map at the top: nineteen
 * functions touching thirty-odd offsets, most of them pinned by two consumers.
 */
#include "uya_overlay_types.h"

extern void playerSoundQueuePattern_Metropolis(int pattern);
extern int playerResolveMovementInputQuadrant_Metropolis(void);
extern void vecNormalizeToLength_Metropolis(float *v, float length);
extern float vecLength_Metropolis(const float *v);
extern void playerZeroMovement_Metropolis(unsigned char *p);
extern void playerUpdateWeaponEffectAnimLayers_Metropolis(unsigned char *p);
extern void playerUpdatePendingWeaponEffectLayers_Metropolis(unsigned char *p);
extern void playerWeaponEffectLayerNoop_Metropolis(unsigned char *p);

extern int g_playerSoundPatternTable[];   /* 0x39eee0, 98 entries */

/* The player structure is 0x4dc0 bytes (playerConstruct). Offsets this file pins:
 *
 *   +0x0120  v  a vector normalised in place against +0x0fb4
 *   +0x0450  w  tweaker moby, index 3
 *   +0x0458  b  per-slot: weapon moby is visible          (slot stride 0x50)
 *   +0x0460  w  per-slot: weapon moby's visibility mask
 *   +0x0474  w  per-slot: weapon kind; 2 means "has a weapon id"
 *   +0x0478  w  per-slot: weapon id
 *   +0x0544  w  tweaker moby, index 2
 *   +0x0628  f  animation clock          +0x062c  f  window length
 *   +0x0630  w  pending anim sequence    +0x0634  w  pending anim frame
 *   +0x0fb4  f  thrust scalar
 *   +0x1094  w  weapon anim scratch, four 16-byte rows from here
 *   +0x1db0  h  two mine-shot short ids, -1 = empty
 *   +0x245c  w  cleared with "who hit me"
 *   +0x24cc  w  who hit me            +0x24d0  w  who hit me, second field
 *   +0x2524  w  the player's Moby
 *   +0x2528  w  the vehicle child moby
 *   +0x2534  w  a substructure pointer (playerConstruct seeds it)
 *   +0x255d  b  remote state           +0x255f  b  remote state validity, 0xFF = none
 *   +0x4d21  b  \
 *   +0x4d23  b   > cleared by the remote movement reset
 *   +0x4d50  q  /
 *   +0x4d8c  w  the authoritative state id
 */
#define P_AUX_VECTOR      0x0120
#define P_TWEAKER_3       0x0450
#define P_SLOT_VISIBLE    0x0458
#define P_SLOT_VIS_MASK   0x0460
#define P_SLOT_KIND       0x0474
#define P_SLOT_WEAPON_ID  0x0478
#define P_TWEAKER_2       0x0544
#define P_ANIM_CLOCK      0x0628
#define P_ANIM_WINDOW     0x062C
#define P_PENDING_SEQ     0x0630
#define P_PENDING_FRAME   0x0634
#define P_THRUST          0x0FB4
#define P_ANIM_SCRATCH    0x1094
#define P_MINE_SHOT_IDS   0x1DB0
#define P_HIT_EXTRA       0x245C
#define P_WHO_HIT_ME      0x24CC
#define P_WHO_HIT_ME_2    0x24D0
#define P_MOBY            0x2524
#define P_VEHICLE_CHILD   0x2528
#define P_SUBSTRUCT_B     0x2534
#define P_REMOTE_STATE    0x255D
#define P_REMOTE_VALID    0x255F
#define P_REMOTE_FLAG_A   0x4D21
#define P_REMOTE_FLAG_B   0x4D23
#define P_REMOTE_BLOCK    0x4D50
#define P_STATE_ID        0x4D8C

#define SLOT_STRIDE       0x50
#define SLOT_KIND_WEAPON  2

#define SOUND_PATTERN_COUNT 98

/* playerPlaySound  15 instructions
 * contract : (int soundIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Bounds-checks against 98 and indexes a table of pattern ids. Out of range returns
 * -1 into `$v0` -- a return value on a `void` function, and one no caller can see
 * unless it was declared `int` somewhere. Reproduced by returning early; the
 * register write is dead either way.
 */
void playerPlaySound_Metropolis(int soundIndex)
{
    if ((unsigned int)soundIndex >= SOUND_PATTERN_COUNT) {
        return;
    }
    playerSoundQueuePattern_Metropolis(g_playerSoundPatternTable[soundIndex]);
}

/* playerSkinGetOwnerPlayerFromPVar70  9 instructions
 * contract : (Moby *skin) -> void *, the owning player or NULL
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Two null checks and two loads: `skin->+0x68` then `->+0x70`. The moby's pVars
 * pointer, then a back-reference stored in them. Both are checked, which is worth
 * noting because most of this cluster checks neither.
 */
void *playerSkinGetOwnerPlayerFromPVar70_Metropolis(Moby *skin)
{
    unsigned char *pvars;

    if (skin == 0) {
        return 0;
    }
    pvars = *(unsigned char **)((char *)skin + 0x68);
    if (pvars == 0) {
        return 0;
    }
    return *(void **)(pvars + 0x70);
}

/* playerGetEquippedWeaponSlot  8 instructions
 * contract : (const unsigned char *p) -> int, the weapon id or -1
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Reads slot 0 only: `+0x474` must be 2 for `+0x478` to mean anything. -1 otherwise.
 * `playerWeaponSlotHasWeaponId14Or15` does the same test on an arbitrary slot, which
 * is what pins `+0x474` as a kind tag rather than a count.
 */
int playerGetEquippedWeaponSlot_Metropolis(const unsigned char *p)
{
    if (*(const int *)(p + P_SLOT_KIND) != SLOT_KIND_WEAPON) {
        return -1;
    }
    return *(const int *)(p + P_SLOT_WEAPON_ID);
}

/* playerWeaponSlotHasWeaponId14Or15  11 instructions
 * contract : (const unsigned char *p, int slot) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * `(id - 14) < 2` unsigned -- ids 14 and 15 in one comparison, the same trick this
 * project has seen on frame windows. A slot whose kind is not 2 gets id -1, and
 * `(-1 - 14)` unsigned is enormous, so the guard falls out of the arithmetic instead
 * of needing its own branch.
 *
 * The slot offset is `slot * 80` computed with a real `mult`, not a shift-add pair:
 * 80 is 16 * 5, so the compiler had a choice and took the multiplier.
 */
int playerWeaponSlotHasWeaponId14Or15_Metropolis(const unsigned char *p, int slot)
{
    const unsigned char *s = p + slot * SLOT_STRIDE;
    int id = -1;

    if (*(const int *)(s + P_SLOT_KIND) == SLOT_KIND_WEAPON) {
        id = *(const int *)(s + P_SLOT_WEAPON_ID);
    }
    return (unsigned int)(id - 14) < 2u;
}

/* playerClearWeaponAnimScratch  12 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Zeroes two words at +0x1094/+0x1098, then four more pairs at +0x10b4/+0x10b8
 * stepping by 16. The loop counts 3 down to 0 inclusive, so it clears **four** rows,
 * not three -- the fifth descending loop in this project to terminate on `bgez`.
 *
 * The first pair is written outside the loop and is 0x20 below the loop's first row,
 * so the cleared region is not contiguous: +0x1094, +0x1098, then +0x10b4 onward.
 */
void playerClearWeaponAnimScratch_Metropolis(unsigned char *p)
{
    unsigned char *row = p;
    int i;

    *(int *)(p + P_ANIM_SCRATCH) = 0;
    *(int *)(p + P_ANIM_SCRATCH + 4) = 0;

    for (i = 3; i >= 0; i--) {
        *(int *)(row + 0x10B4) = 0;
        *(int *)(row + 0x10B8) = 0;
        row += 16;
    }
}

/* playerResetWhoHitMe  7 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * `+0x24cc` gets 0xFFFFFFFF built with `lui`+`ori`, `+0x24d0` gets -1 from an
 * `addiu`, and `+0x245c` gets 0. Two identical values materialised two different
 * ways in seven instructions, which is a scheduling artefact rather than a
 * distinction: the wide constant was already live.
 */
void playerResetWhoHitMe_Metropolis(unsigned char *p)
{
    *(int *)(p + P_WHO_HIT_ME) = -1;
    *(int *)(p + P_WHO_HIT_ME_2) = -1;
    *(int *)(p + P_HIT_EXTRA) = 0;
}

/* playerGetMovementInputPadRingOffset  14 instructions
 * contract : (void) -> int, 12 or 0
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Quadrant 2 gets 0, everything else gets 12. The 12 is loaded before the call and
 * conditionally replaced afterwards through a branch-likely, so the common case
 * costs no branch.
 */
int playerGetMovementInputPadRingOffset_Metropolis(void)
{
    if (playerResolveMovementInputQuadrant_Metropolis() == 2) {
        return 0;
    }
    return 12;
}

/* playerSetPendingAnimFrameWindow  16 instructions
 * contract : (unsigned char *p, int sequence, int frame) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Stores a pending sequence and frame, but only after checking the frame against the
 * sequence's real length -- reached through the player's moby, its class, the class's
 * sequence table and that record's `+0x10`. Five loads to validate two stores.
 *
 * ## The sequence index is not the one being set
 *
 * The bound is looked up using the moby's **current** sequence (`moby->+0x43`), not
 * the `sequence` argument. So the frame is validated against whatever is playing
 * now, and a caller switching sequence and frame together can be validated against
 * the wrong record. Reproduced as written; it is the kind of thing that only bites
 * when the two sequences differ in length.
 *
 * A negative sequence is rejected outright, which is the only use of the argument
 * before it is stored.
 */
void playerSetPendingAnimFrameWindow_Metropolis(unsigned char *p, int sequence,
                                                int frame)
{
    unsigned char *moby;
    unsigned char *cls;
    unsigned char *seqRec;

    if (sequence < 0) {
        return;
    }
    moby = *(unsigned char **)(p + P_MOBY);
    cls = *(unsigned char **)(moby + 0x24);
    seqRec = *(unsigned char **)(cls + moby[0x43] * 4 + 0x48);
    if (frame >= seqRec[0x10]) {
        return;
    }
    *(int *)(p + P_PENDING_FRAME) = frame;
    *(int *)(p + P_PENDING_SEQ) = sequence;
}

/* playerAnimTimePassedWindow  14 instructions
 * contract : (const unsigned char *p, float t) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * True when `t` is behind the animation clock by more than the window at `+0x62c`.
 * Written as two tests with the result materialised in delay slots, so all three
 * paths -- ahead of the clock, inside the window, past it -- fall out without a
 * single branch to a common tail.
 */
int playerAnimTimePassedWindow_Metropolis(const unsigned char *p, float t)
{
    float clock = *(const float *)(p + P_ANIM_CLOCK);

    if (!(t < clock)) {
        return 0;
    }
    if (clock - t <= *(const float *)(p + P_ANIM_WINDOW)) {
        return 1;
    }
    return 0;
}

/* playerNormalizeMotionToThrustScalar  8 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * `vecNormalizeToLength(p + 0x120, p->+0xfb4)` -- rescales the vector at +0x120 to
 * the thrust scalar's magnitude. The float argument is loaded into `$f12` before the
 * integer one is adjusted, because the two travel in independent register files.
 */
void playerNormalizeMotionToThrustScalar_Metropolis(unsigned char *p)
{
    vecNormalizeToLength_Metropolis((float *)(p + P_AUX_VECTOR),
                                    *(float *)(p + P_THRUST));
}

/* playerUpdateWeaponEffectLayers  13 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Three calls in order, all with the same argument. The third,
 * `playerWeaponEffectLayerNoop`, is eight bytes of `jr $ra` -- a stub that was
 * presumably a third stage once. Kept, because a call to a noop is still a call and
 * removing it would change the frame.
 */
void playerUpdateWeaponEffectLayers_Metropolis(unsigned char *p)
{
    playerUpdateWeaponEffectAnimLayers_Metropolis(p);
    playerUpdatePendingWeaponEffectLayers_Metropolis(p);
    playerWeaponEffectLayerNoop_Metropolis(p);
}

/* playerGetTweakerMoby  14 instructions
 * contract : (const unsigned char *p, const void *moby) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * MISNOMER: it returns an **index**, not a moby. Given a moby it says which of the
 * player's three tweaker slots that moby is:
 *
 *   NULL           -> 1
 *   the player moby (+0x2524) -> 2
 *   +0x544         -> 0
 *   +0x450         -> whatever the load leaves, i.e. the +0x450 moby itself
 *
 * The last row is the interesting one: the final `jr` returns `+0x450`'s contents
 * rather than an index, so the function is inconsistent about its own return type
 * when nothing matches. Reproduced. A caller comparing the result against 0, 1 or 2
 * will read a pointer as an index in the fallthrough case.
 */
int playerGetTweakerMoby_Metropolis(const unsigned char *p, const void *moby)
{
    if (moby == 0) {
        return 1;
    }
    if (moby == *(const void *const *)(p + P_MOBY)) {
        return 2;
    }
    if (moby == *(const void *const *)(p + P_TWEAKER_2)) {
        return 0;
    }
    return *(const int *)(p + P_TWEAKER_3);   /* not an index; see the note */
}

/* playerRememberMineShotShortId  14 instructions
 * contract : (unsigned char *p, short id) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Two slots at +0x1db0. The first free one (-1) takes the id; if both are occupied
 * the **second** is overwritten unconditionally, through a separate store with a
 * baked-in +0x1db2. So slot 0 is sticky and slot 1 is the rolling one -- the oldest
 * mine is never forgotten, the second-oldest always is.
 */
void playerRememberMineShotShortId_Metropolis(unsigned char *p, short id)
{
    short *slots = (short *)(p + P_MINE_SHOT_IDS);
    int i;

    for (i = 0; i < 2; i++) {
        if (slots[i] == -1) {
            slots[i] = id;
            return;
        }
    }
    slots[1] = id;
}

/* playerMeasureClampedInputVectorLength  14 instructions
 * contract : (const unsigned char *unused, const float *v) -> float
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * `min(vecLength(v), 1.0f)`. The first parameter is never read; the vector comes in
 * `$a1` and is moved to `$a0` for the call. Declared because both registers are set
 * at every call site.
 */
float playerMeasureClampedInputVectorLength_Metropolis(const unsigned char *unused,
                                                       const float *v)
{
    float length = vecLength_Metropolis(v);

    (void)unused;
    return (length > 1.0f) ? 1.0f : length;
}

/* playerGetVehicleMobyLocal  7 instructions
 * contract : (const unsigned char *p) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The vehicle child at +0x2528, then its `+0x2d0`. NULL-checked once, at the first
 * level only -- the second load is unguarded, which is fine because it is a field of
 * a pointer that was just checked.
 */
void *playerGetVehicleMobyLocal_Metropolis(const unsigned char *p)
{
    const unsigned char *vehicle = *(const unsigned char *const *)(p + P_VEHICLE_CHILD);

    if (vehicle == 0) {
        return 0;
    }
    return *(void *const *)(vehicle + 0x2D0);
}

/* playerUpdateWeaponMobySlotRemote  13 instructions
 * contract : (unsigned char *p, int slot) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Sets the slot's visible byte from `mask & substruct->+0x1a0`. Note the mask is
 * per-slot (`+0x460`) while the test value is per-player, so one word gates every
 * slot's visibility and the slot supplies which bits it cares about.
 */
void playerUpdateWeaponMobySlotRemote_Metropolis(unsigned char *p, int slot)
{
    unsigned char *s = p + slot * SLOT_STRIDE;
    unsigned char *sub = *(unsigned char **)(p + P_SUBSTRUCT_B);

    s[P_SLOT_VISIBLE] =
        (*(int *)(sub + 0x1A0) & *(int *)(s + P_SLOT_VIS_MASK)) ? 1 : 0;
}

/* playerZeroMovementRemote  12 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * `playerZeroMovement` plus three stores the local version does not do: two bytes
 * and a whole quadword at +0x4d50, zeroed with `sq`. The quadword is why the offsets
 * are not contiguous -- +0x4d21 and +0x4d23 straddle a byte that is deliberately
 * left alone.
 */
void playerZeroMovementRemote_Metropolis(unsigned char *p)
{
    playerZeroMovement_Metropolis(p);
    p[P_REMOTE_FLAG_B] = 0;
    *(long long *)(p + P_REMOTE_BLOCK) = 0;
    *(long long *)(p + P_REMOTE_BLOCK + 8) = 0;
    p[P_REMOTE_FLAG_A] = 0;
}

/* playerAllowRemoteLedgeGrabRemote  16 instructions
 * contract : (const unsigned char *p) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Three ways to say yes, checked in order: no pending remote state (`+0x255f` is
 * 0xFF), the pending state is 23, or the authoritative state is 23, 24 or 25.
 * The last is `(state - 23) < 3` unsigned.
 *
 * ## The two state fields are a byte and a word, and they are not the same field
 *
 * `+0x255d` is the byte the remote packet carries; `+0x4d8c` is the word the local
 * simulation believes. The function accepts either, which is what lets a ledge grab
 * start on the frame the packet arrives rather than the frame after it is applied.
 */
int playerAllowRemoteLedgeGrabRemote_Metropolis(const unsigned char *p)
{
    if (p[P_REMOTE_VALID] == 0xFF) {
        return 1;
    }
    if (p[P_REMOTE_STATE] == 23) {
        return 1;
    }
    return (unsigned int)(*(const int *)(p + P_STATE_ID) - 23) < 3u;
}

/* playerAllowRemoteDeathRemote  14 instructions
 * contract : (const unsigned char *p, int state) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The same shape as the ledge grab one, with two differences: the pending state it
 * accepts is 57 rather than 23, and the authoritative state is compared against the
 * **caller's** value rather than a constant range. So the caller decides what counts
 * as dead, and the function only knows that 57 is the wire encoding of it.
 */
int playerAllowRemoteDeathRemote_Metropolis(const unsigned char *p, int state)
{
    if (p[P_REMOTE_VALID] == 0xFF) {
        return 1;
    }
    if (p[P_REMOTE_STATE] == 57) {
        return 1;
    }
    return *(const int *)(p + P_STATE_ID) == state;
}
