/* Player state events, history samples and small sound/anim helpers (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void mobySetStateAndRememberPrevious_Metropolis(Moby *m, int state, int prev);
extern void mobyAnimRefreshFramePointers_Metropolis(void *moby);
extern void playerRefreshIdealThrustFromPad_Metropolis(unsigned char *p, int arg,
                                                       float scale);
extern void vecScale_Metropolis(float *dst, const float *src, float k);
extern void soundPlayIndexedGlobalVariant_Metropolis(int index, int variant,
                                                     int flag, int arg3,
                                                     void *moby, int scaled);
extern void uiMarkPlayerRosterSlotDirty_Metropolis(int slot);
extern void playerQueueStateEventNotification_Metropolis(unsigned char *p, int event);
extern void *vaFindPlayerByHandle_Metropolis(int handle);

extern unsigned char g_netSession[];       /* 0x1a5e50, base ELF */
#define SESSION_LOCAL_PEER 0x008
#define SESSION_TIME_BASE  0x128
#define SESSION_NO_SEND    0x170
#define SESSION_PEER_SLOT  0x6AD   /* byte, indexed off a per-player word */
#define SESSION_LAST_SEEN  0x7B0   /* word array, indexed by the byte above */
#define SESSION_VARIANT    0x0A4   /* byte at +0xa4 of a per-player block at +0x5990 */

extern int g_playerStateEventBlockIds[];   /* 0x2404f0, one word per roster slot */
extern unsigned char g_playerStateEventBits[];  /* 0x1fc920, 496 bytes per block */
extern float g_playerWalkThrustBase;       /* 0x246190 */
extern int g_playerHandleXorKey;           /* 0x240640 */
extern unsigned char g_playerSoundBlocks[];/* 0x249a80 */

#define STATE_EVENT_BLOCK_BYTES 496

/* Player offsets, on top of accessors.c and small_helpers.c:
 *   +0x00a0  q  the position sample copied into the history ring
 *   +0x0140/+0x0150/+0x0120/+0x0190  v  the four vectors scaled together
 *   +0x04a0  w  non-zero enables the weapon-id-14 sound variant
 *   +0x04c8  w  weapon id tested against 14
 *   +0x0fb0  f  ideal thrust
 *   +0x1078  w  the resolved replicated-target moby
 *   +0x1dc0  q  32-entry position history ring
 *   +0x2348  w  ring write index          +0x234c  w  ring fill count, capped at 32
 *   +0x2468  f  a per-player thrust multiplier
 *   +0x24a8  h  roster-dirty countdown    +0x24aa  b  roster-dirty flag
 *   +0x24c9  b  roster slot
 *   +0x251c  w  the carried flag reference
 *   +0x2544  w  offset of this player's session block
 */
#define P_POSITION       0x00A0
#define P_VEC_A          0x0140
#define P_VEC_B          0x0150
#define P_VEC_C          0x0120
#define P_VEC_D          0x0190
#define P_SOUND_ENABLE   0x04A0
#define P_SOUND_WEAPON   0x04C8
#define P_ANIM_CLOCK     0x0628
#define P_IDEAL_THRUST   0x0FB0
#define P_THRUST         0x0FB4
#define P_REPL_TARGET    0x1078
#define P_HISTORY        0x1DC0
#define P_HISTORY_INDEX  0x2348
#define P_HISTORY_COUNT  0x234C
#define P_THRUST_MUL     0x2468
#define P_ROSTER_TIMER   0x24A8
#define P_ROSTER_DIRTY   0x24AA
#define P_ROSTER_SLOT    0x24C9
#define P_CARRIED_FLAG   0x251C
#define P_MOBY           0x2524
#define P_SESSION_BLOCK  0x2544
#define P_REMOTE_SOURCE  0x2558
#define P_IS_LOCAL       0x1A14

#define HISTORY_ENTRIES  32

#define SOUND_BLOCK_BYTES 0x80
#define SOUND_SLOT_BYTES  0x10
#define SOUND_SLOTS       8

/* playerTurretChildInit  26 instructions
 * contract : (Moby *m) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Initialises a turret child from its owner. Everything comes through two hops:
 * the moby's pVars at `+0x68`, then the owner pointer those hold at `+0x1f8`.
 *
 * ## Two quadwords are copied and one float is decremented between them
 *
 * `owner + 0x290` lands at `m + 0x10` -- the moby's position -- and then the Z at
 * `m + 0x18` has 1.0 subtracted. So the turret spawns exactly one unit below its
 * owner's reference point, and the adjustment is applied to the copy rather than
 * being folded into the source.
 *
 * The second quadword, `owner + 0x2a0` to `m + 0xf0`, is copied whole with no
 * adjustment.
 *
 * ## 50.0f is written into the owner, not the child
 *
 * `owner + 0x308` and `owner + 0x30c` both get 50.0f. A child initialiser reaching
 * back to write two fields of its parent is worth flagging: whatever those are, the
 * turret's existence is what sets them.
 */
void playerTurretChildInit_Metropolis(Moby *m)
{
    unsigned char *mb = (unsigned char *)m;
    unsigned char *pvars = *(unsigned char **)(mb + 0x68);
    unsigned char *owner;

    *(int *)(pvars + 0x1F0) = 0;
    *(int *)(pvars + 0x1E0) = 0;
    owner = *(unsigned char **)(pvars + 0x1F8);

    *(float *)(owner + 0x30C) = 50.0f;
    *(float *)(owner + 0x308) = 50.0f;

    *(long long *)(mb + 0x10) = *(long long *)(owner + 0x290);
    *(long long *)(mb + 0x18) = *(long long *)(owner + 0x298);
    *(float *)(mb + 0x18) -= 1.0f;

    *(long long *)(mb + 0xF0) = *(long long *)(owner + 0x2A0);
    *(long long *)(mb + 0xF8) = *(long long *)(owner + 0x2A8);

    mobySetStateAndRememberPrevious_Metropolis(m, 1, -1);
}

/* playerSoundClearQueuedPatternGroup  24 instructions
 * contract : (const unsigned char *owner) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The sibling of `playerSoundSilencePatternGroup`, addressing the same block the
 * same way, and different in two ways that matter:
 *
 *   - it clears `+0x00` (queued) rather than `+0x01` (playing)
 *   - it walks the eight slots **backwards**, from `+0x70` down, and does not stop
 *     early
 *
 * So silencing is a forward walk that halts at the first gap, and clearing is a
 * backward walk that touches every slot unconditionally. Two functions ten
 * instructions apart with opposite loop directions is the kind of thing a shared
 * helper would have erased.
 */
void playerSoundClearQueuedPatternGroup_Metropolis(const unsigned char *owner)
{
    unsigned char *slot;
    int group;
    int i;

    if (owner == 0) {
        return;
    }
    group = owner[0x557];
    if (group == 0xFF) {
        return;
    }
    slot = g_playerSoundBlocks + ((owner[0x54C] * 4 + group) << 7)
           + (SOUND_SLOTS - 1) * SOUND_SLOT_BYTES;

    for (i = SOUND_SLOTS - 1; i >= 0; i--) {
        slot[0x00] = 0;
        slot -= SOUND_SLOT_BYTES;
    }
}

/* playerRecordPositionHistorySample  25 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Pushes the position quadword at `+0xa0` into a 32-entry ring at `+0x1dc0`.
 *
 * ## The wrap is a signed modulo done the compiler's way
 *
 * `next + 31` is selected over `next` by a `movn` on `-1 < next`, then the result is
 * shifted right five and back left five and subtracted. That is `next % 32` for
 * signed values -- the bias makes truncation round toward zero for negatives. Since
 * the index is never negative in practice the bias is dead, but it is what the
 * compiler emits for `%` on an `int`, and its presence is evidence the field is
 * declared signed rather than unsigned.
 *
 * ## The count saturates, the index wraps
 *
 * `+0x234c` is incremented and then clamped to 32 by an explicit store, while
 * `+0x2348` wraps. So the count says how much of the ring is valid and stops
 * growing; a reader must use it as a length, not as a write position.
 */
void playerRecordPositionHistorySample_Metropolis(unsigned char *p)
{
    int index = *(int *)(p + P_HISTORY_INDEX);
    int count;

    *(long long *)(p + index * 16 + P_HISTORY) =
        *(long long *)(p + P_POSITION);
    *(long long *)(p + index * 16 + P_HISTORY + 8) =
        *(long long *)(p + P_POSITION + 8);

    index = *(int *)(p + P_HISTORY_INDEX);
    count = *(int *)(p + P_HISTORY_COUNT);

    *(int *)(p + P_HISTORY_COUNT) = count + 1;
    *(int *)(p + P_HISTORY_INDEX) = (index + 1) % HISTORY_ENTRIES;

    if (count + 1 >= HISTORY_ENTRIES + 1) {
        *(int *)(p + P_HISTORY_COUNT) = HISTORY_ENTRIES;
    }
}

/* playerSnapLocalMobyAnimFrame  25 instructions
 * contract : (unsigned char *p, int sequence, int frame) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Forces the player's moby onto a sequence and frame, filling in both halves of the
 * animation block's frame pair: `+0x40` gets `frame` and `+0x41` gets `frame + 1`,
 * so the moby is placed at the *start* of the interval rather than on the frame
 * itself. `+0x42` and `+0x43` both get the sequence, which is the encoding for "no
 * blend in flight" -- the same convention `mobyAnimTickMain` reads.
 *
 * ## The clamp applies only to the second frame
 *
 * `frame + 1` is compared against `frameCount - 1` and clamped; `frame` itself is
 * not checked at all. So a caller passing the last frame gets `+0x40` past the end
 * and `+0x41` clamped onto it, leaving both pointing at the same frame -- a
 * zero-length interval rather than an out-of-range one.
 *
 * `+0x44` (progress) is zeroed in a delay slot, and the frame pointers are refreshed
 * afterwards, in that order.
 */
void playerSnapLocalMobyAnimFrame_Metropolis(unsigned char *p, int sequence,
                                             int frame)
{
    unsigned char *moby = *(unsigned char **)(p + P_MOBY);
    unsigned char *cls;
    unsigned char *seqRec;

    moby[0x41] = (unsigned char)(frame + 1);
    moby[0x40] = (unsigned char)frame;

    cls = *(unsigned char **)(moby + 0x24);
    seqRec = *(unsigned char **)(cls + sequence * 4 + 0x48);
    if (seqRec[0x10] - 1 < (unsigned char)(frame + 1)) {
        moby[0x41] = (unsigned char)(seqRec[0x10] - 1);
    }

    moby[0x43] = (unsigned char)sequence;
    moby[0x42] = (unsigned char)sequence;
    *(int *)(moby + 0x44) = 0;
    mobyAnimRefreshFramePointers_Metropolis(moby);
}

/* playerGetAnimAimPitchOverride  26 instructions
 * contract : (const unsigned char *p, int state, float *out) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Writes a fixed aim pitch for three specific states once their animation clock has
 * run past 25.0, and reports whether it did.
 *
 * ## The accepted states are 28, 29 and 31 -- not a range
 *
 * `state < 28` rejects, `state < 30` accepts, `state == 31` accepts, everything else
 * rejects. **30 falls through the gap.** Written as two `slti`s and an equality,
 * which reads as a range at a glance and is not one.
 *
 * `*out` is zeroed in the very first delay slot, so every rejecting path still
 * clears the caller's float. The override itself is 0xbfbde44e, about -1.4834
 * radians -- roughly -85 degrees, i.e. aiming nearly straight down.
 */
int playerGetAnimAimPitchOverride_Metropolis(const unsigned char *p, int state,
                                             float *out)
{
    float clock;

    *(int *)out = 0;

    if (state < 28) {
        return 0;
    }
    if (state >= 30 && state != 31) {
        return 0;
    }
    clock = *(const float *)(p + P_ANIM_CLOCK);
    if (!(25.0f < clock)) {
        return 0;
    }
    *(unsigned int *)out = 0xBFBDE44Eu;
    return 1;
}

/* playerRefreshIdealThrustForWalk  28 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Asks the pad helper for an ideal thrust, then -- only if the result came out
 * positive -- **overwrites it** with `g_playerWalkThrustBase * (1/60) * p->+0x2468`.
 *
 * So the pad's answer is used as a predicate, not as a value. A reconstruction that
 * scaled the pad's result instead of replacing it would behave identically whenever
 * the two happen to agree and diverge silently otherwise.
 *
 * The 1/60 is 0x3c888889, materialised inline rather than loaded, which is why it
 * does not appear in the constant pool.
 */
void playerRefreshIdealThrustForWalk_Metropolis(unsigned char *p)
{
    playerRefreshIdealThrustFromPad_Metropolis(p, 0, 1.0f);

    if (!(0.0f < *(float *)(p + P_IDEAL_THRUST))) {
        return;
    }
    *(float *)(p + P_IDEAL_THRUST) =
        g_playerWalkThrustBase * (1.0f / 60.0f) * *(float *)(p + P_THRUST_MUL);
}

/* playerScaleAuxMovementVector  29 instructions
 * contract : (unsigned char *p, float k) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Scales four vectors and one scalar by the same factor, in place. The four are
 * +0x140, +0x150, +0x120 and +0x190 -- a subset of the nine `playerZeroMovement`
 * clears, which is what identifies them as the velocity-like ones.
 *
 * `k` is kept in `$f20` across all four calls, which is why the function saves an
 * FPU callee-saved register it would not otherwise need.
 */
void playerScaleAuxMovementVector_Metropolis(unsigned char *p, float k)
{
    vecScale_Metropolis((float *)(p + P_VEC_A), (const float *)(p + P_VEC_A), k);
    vecScale_Metropolis((float *)(p + P_VEC_B), (const float *)(p + P_VEC_B), k);
    vecScale_Metropolis((float *)(p + P_VEC_C), (const float *)(p + P_VEC_C), k);
    vecScale_Metropolis((float *)(p + P_VEC_D), (const float *)(p + P_VEC_D), k);
    *(float *)(p + P_THRUST) *= k;
}

/* playerPlayIndexedAnimVariantSound  23 instructions
 * contract : (unsigned char *p, int index, int variant, int enable, int scale)
 *            -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Six arguments go out and two of them are computed here.
 *
 * ## The variant flag needs both a switch and a specific weapon
 *
 * `p->+0x4a0` non-zero **and** `p->+0x4c8 == 14`. The equality is done as
 * `(x ^ 14) < 1` unsigned, which is the same idiom the weapon-slot predicate uses
 * for its pair. With `+0x4a0` clear the flag is forced to zero without the weapon
 * ever being read.
 *
 * ## The scale is `(scale << 10) / 30` with a real divide
 *
 * Not a reciprocal multiply -- 30 is not a power of two and the compiler emitted
 * `div`. The `<< 10` first means the intended units are 1/1024ths, so this is
 * "scale, as a fraction of thirty, in 10-bit fixed point".
 *
 * ## `enable` is checked before anything else
 *
 * A zero fourth argument returns immediately, before either global is read. So the
 * caller's guard is inside the callee, which is why `playerPlayJumpLandSound` passes
 * a literal 1.
 */
void playerPlayIndexedAnimVariantSound_Metropolis(unsigned char *p, int index,
                                                  int variant, int enable,
                                                  int scale)
{
    int flag = 0;

    if (enable == 0) {
        return;
    }
    if (*(int *)(p + P_SOUND_ENABLE) != 0) {
        flag = (*(int *)(p + P_SOUND_WEAPON) == 14);
    }
    soundPlayIndexedGlobalVariant_Metropolis(index, variant, flag, 0,
                                             *(void **)(p + P_MOBY),
                                             (scale << 10) / 30);
}

/* playerClearCarriedFlagReferenceAndMarkRosterDirty  25 instructions
 * contract : (unsigned char *p, int force) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Drops the carried-flag reference at `+0x251c` and marks the UI roster slot dirty.
 *
 * ## A local player ignores the second argument entirely
 *
 * The `+0x1a14` test jumps **past** the `force` check, so for a local player the
 * clear always happens. A remote player needs `force`. That asymmetry is a
 * branch-likely into the middle of the function and is easy to read as a plain early
 * return.
 *
 * ## The roster timer is set only if it is not already running
 *
 * `+0x24a8` gets 20 only when it reads zero, so a second drop inside the window does
 * not extend it. The dirty flag at `+0x24aa` is set unconditionally, which means the
 * flag and the timer disagree about how many drops happened -- deliberately, since
 * the flag is a latch and the timer is a debounce.
 */
void playerClearCarriedFlagReferenceAndMarkRosterDirty_Metropolis(unsigned char *p,
                                                                  int force)
{
    if (p[P_IS_LOCAL] == 0 && force == 0) {
        return;
    }
    if (*(int *)(p + P_CARRIED_FLAG) == 0) {
        return;
    }

    *(int *)(p + P_CARRIED_FLAG) = 0;
    p[P_ROSTER_DIRTY] = 1;
    uiMarkPlayerRosterSlotDirty_Metropolis(p[P_ROSTER_SLOT]);

    if (*(short *)(p + P_ROSTER_TIMER) != 0) {
        return;
    }
    *(short *)(p + P_ROSTER_TIMER) = 20;
}

/* playerIsActiveOrRecentlyUpdated  24 instructions
 * contract : (const unsigned char *p) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two session offsets 0x6ad and 0x7b0 are named from this use alone
 *
 * Four answers in one function, in order:
 *
 *   1. session sending disabled -> **1**, before `p` is even tested
 *   2. `p` is NULL -> 0
 *   3. `p` is local -> 1
 *   4. otherwise -> the peer was seen within 151 time units
 *
 * Row 1 is the interesting one. With networking off every player counts as active,
 * including a NULL one -- the null check is downstream of it. So in single-player
 * this function is a constant, which is presumably the point.
 *
 * The staleness lookup is three indirections: the player's remote source gives a
 * word, that word offsets into the session block to reach a byte, and that byte
 * indexes a word array of last-seen stamps. Each step is a different width.
 */
int playerIsActiveOrRecentlyUpdated_Metropolis(const unsigned char *p)
{
    const unsigned char *source;
    int slot;
    int lastSeen;

    if (*(const int *)(g_netSession + SESSION_NO_SEND) != 0) {
        return 1;
    }
    if (p == 0) {
        return 0;
    }
    if (p[P_IS_LOCAL] != 0) {
        return 1;
    }

    source = *(const unsigned char *const *)(p + P_REMOTE_SOURCE);
    slot = g_netSession[SESSION_PEER_SLOT + *(const int *)source];
    lastSeen = *(const int *)(g_netSession + SESSION_LAST_SEEN + slot * 4);

    return (*(const int *)(g_netSession + SESSION_TIME_BASE) - lastSeen) < 151;
}

/* playerMarkStateEventBit  29 instructions
 * contract : (unsigned char *p, int bit) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Sets one bit in a per-player bitmap. Local players only -- a remote player returns
 * before anything is computed.
 *
 * ## The address takes four pieces
 *
 * `g_playerStateEventBits + blockId * 496 + (bit / 32) * 4`, where `blockId` comes
 * from `g_playerStateEventBlockIds[p->+0x24c9]`. Two table lookups and a divide to
 * reach one word.
 *
 * ## The word index is a signed divide, the shift is not
 *
 * `bit / 32` uses the `+31`-then-`movn` bias for negatives, exactly as the position
 * history's modulo does. But the bit itself is applied with `sllv`, which masks the
 * count to five bits and has no notion of sign. So a negative `bit` selects a word
 * *below* the block and a bit position from its low five bits -- the two halves of
 * the same value are interpreted incompatibly.
 *
 * No caller was read, so this is a note rather than a hazard: nothing here
 * establishes that `bit` can be negative. What it does establish is that the field
 * is declared signed, or the bias would not be there.
 */
void playerMarkStateEventBit_Metropolis(unsigned char *p, int bit)
{
    int blockId;
    int *word;

    if (p[P_IS_LOCAL] == 0) {
        return;
    }
    blockId = g_playerStateEventBlockIds[p[P_ROSTER_SLOT]];
    word = (int *)(g_playerStateEventBits + blockId * STATE_EVENT_BLOCK_BYTES
                   + (bit / 32) * 4);
    *word |= 1 << bit;
}

/* playerQueueStateEventVariantNotification  28 instructions
 * contract : (unsigned char *p, int event, int variant) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Queues one of two notifications depending on a per-player session byte, then marks
 * the bit for `event` either way.
 *
 * ## The bit that gets marked is not the notification that was queued
 *
 * When the session byte is set, the **variant** is queued and the **event** bit is
 * marked. When it is clear, the event is queued and the event bit is marked. So the
 * bitmap always records the base event while the notification may be the variant --
 * which is what lets a reader ask "did this happen" without knowing which form the
 * player saw.
 *
 * That is a two-instruction difference in the disassembly (`$5` set from `$6` versus
 * from `$17`) and inverting it would produce a bitmap that disagrees with itself
 * between players.
 */
void playerQueueStateEventVariantNotification_Metropolis(unsigned char *p, int event,
                                                         int variant)
{
    const unsigned char *block =
        g_netSession + 0x5990 + *(const int *)(p + P_SESSION_BLOCK);

    if (block[SESSION_VARIANT] != 0) {
        playerQueueStateEventNotification_Metropolis(p, variant);
    } else {
        playerQueueStateEventNotification_Metropolis(p, event);
    }
    playerMarkStateEventBit_Metropolis(p, event);
}

/* playerResolveReplicatedTargetOwnerHandle  27 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Decodes an obfuscated player handle out of the replication block and caches the
 * resulting moby at `+0x1078`. Remote players only -- a local player returns first.
 *
 * ## The handle is XOR-obfuscated with a global key
 *
 * `source->+0x04`, then that record's `+0x50`, XORed with `g_playerHandleXorKey`.
 * The result is compared against 0xFFFFFFFF as the "no target" sentinel -- so the
 * sentinel is stored *obfuscated* too, and the comparison happens after the XOR
 * rather than before.
 *
 * This is the second XOR-obfuscated field family in this codebase, after the player
 * state marker. The pattern is the same: a key that cancels, a sentinel that
 * survives the transform, and nothing in the field name to suggest either.
 *
 * ## Three chances to bail and all of them leave +0x1078 untouched
 *
 * The sentinel, a failed handle lookup, and the local-player test all return without
 * writing. So a stale target survives a frame where the handle cannot be resolved,
 * rather than being cleared -- which is a decision, not an oversight, and the kind a
 * "safer" reconstruction would quietly reverse.
 */
void playerResolveReplicatedTargetOwnerHandle_Metropolis(unsigned char *p)
{
    const unsigned char *source;
    const unsigned char *record;
    int handle;
    unsigned char *target;

    if (p[P_IS_LOCAL] != 0) {
        return;
    }
    source = *(const unsigned char *const *)(p + P_REMOTE_SOURCE);
    record = *(const unsigned char *const *)(source + 0x04);
    handle = *(const int *)(record + 0x50) ^ g_playerHandleXorKey;
    if (handle == -1) {
        return;
    }
    target = (unsigned char *)vaFindPlayerByHandle_Metropolis(handle);
    if (target == 0) {
        return;
    }
    *(int *)(p + P_REPL_TARGET) = *(int *)(target + P_MOBY);
}
