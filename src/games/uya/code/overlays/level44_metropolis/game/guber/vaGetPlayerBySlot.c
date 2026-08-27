/* shelf-compile-profile: packed_frame */
#include "uya_overlay_types.h"

/* Engine-helper accessors and the fast countdown-timer family (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *vaPlayerStructArray_Metropolis[8];
extern int *vaGetDamager_Metropolis(void *moby);
extern void *vaGetMobyFunctions_Metropolis(void *moby);

extern float g_frameDelta;       /* %gp_rel -28196 */
extern int *g_activePlayerCount; /* *(int **)0x2412a0 */
extern unsigned char *g_matchSetup;  /* *(void **)0x2417c0 */

#define PLAYER_TABLE_BASE 0x2F77C0
#define PLAYER_STRIDE     17664   /* 0x4500 */

#define P_UID          0x0000
#define P_LOCAL_INDEX  0x0008

#define MOBY_DAMAGE_SLOT 0x00A8
#define DAMAGE_SLOT_BASE 0x25FC80
#define DAMAGE_SLOT_SIZE 0x40
#define DAMAGE_SLOT_MASK 0x24
#define DAMAGE_SLOT_OWNER 0x38

#define SETUP_SHORT_IDS 0x00E0

/* vaFastDecTimeInt  12 instructions
 * contract : (int *timer) -> int
 * confidence: high
 * matchable: NO -- hand-written assembly
 * risks    : none
 *
 * ## THIS WHOLE FAMILY IS HAND-WRITTEN ASSEMBLY
 *
 * Four tells, all present: trapping `addi` where the compiler emits `addiu` (four times in
 * twelve instructions), a `pmaxw` MMI instruction with no C expression behind it, a branch
 * whose delay slot carries the store that the branch's own condition depends on, and the
 * `dsll32`/`slti` sign trick in the float variant below.
 *
 * The C here reproduces the semantics. It will not reproduce the bytes, and no C will.
 *
 * ## THE RETURN IS THREE-VALUED, NOT A BOOLEAN
 *
 *     1  the timer was already zero -- nothing happened
 *     0  decremented, still running
 *     2  decremented to zero on this call
 *
 * So `if (vaFastDecTimeInt(t))` is true both when the timer expired *now* and when it had
 * already expired, which is why callers that want the edge compare against 2.
 *
 * ## `pmaxw` clamps to 1 before the decrement, and only matters for negatives
 *
 * The `beqz` above it already sent zero to the early exit, so `max(x, 1)` can only change a
 * *negative* timer -- which it pulls up to 1 so the decrement lands on 0 and the function
 * reports the edge. A corrupted timer self-heals in one call rather than counting down from
 * INT_MIN.
 */
int vaFastDecTimeInt_Metropolis(int *timer)
;

/* vaFastDecTimeShort  12 instructions
 * contract : (short *timer) -> int
 * confidence: high
 * matchable: NO -- hand-written assembly
 * risks    : none
 *
 * The same twelve instructions with `lh`/`sh`. See the note above.
 */
int vaFastDecTimeShort_Metropolis(short *timer)
;

/* vaFastDecTimeByte  12 instructions
 * contract : (unsigned char *timer) -> int
 * confidence: high
 * matchable: NO -- hand-written assembly
 * risks    : none
 *
 * The same again with `lbu`/`sb`. Note the load is *unsigned* here while the int and short
 * variants sign-extend, so the `pmaxw` clamp is unreachable in this one -- a byte timer
 * cannot be negative. The instruction is emitted regardless.
 */
int vaFastDecTimeByte_Metropolis(unsigned char *timer)
;

/* vaFastDecTimeFloat  16 instructions
 * contract : (float *timer) -> int
 * confidence: high
 * matchable: NO -- hand-written assembly
 * risks    : none
 *
 * ## IT RETURNS A DIFFERENT CONVENTION FROM ITS THREE SIBLINGS
 *
 *      0  decremented by the frame delta, still running
 *     -1  was already at or below zero
 *     -2  reached zero on this call
 *
 * Negative where the integer variants are positive. A caller written against
 * `vaFastDecTimeInt`'s `== 2` and pointed at this one silently never fires; a caller using
 * plain truthiness works with both. Worth flagging for anything that switches types.
 *
 * ## The sign test is a 64-bit shift of the float's raw bits
 *
 *     mfc1   $1, $f1        -- the float's bit pattern as an integer
 *     dsll32 $1, $1, 0      -- into the upper half of a 64-bit register
 *     slti   $2, $1, 1      -- signed 64-bit compare
 *     sub    $2, $2, $1     -- $1 is 2 here; trapping subtract
 *
 * True exactly when the float was negative or exactly +0.0. No FP compare, no branch -- and
 * `sub` rather than `subu`. This is the clearest hand-written tell in the family.
 *
 * ## It decrements by a frame delta, not by one
 *
 * `g_frameDelta` at `%gp_rel -28196`. So float timers are in seconds and integer timers are
 * in frames, and the two families are not interchangeable even ignoring the return values.
 */
int vaFastDecTimeFloat_Metropolis(float *timer)
;

/* vaGetPlayerBySlot  6 instructions
 * contract : (int slot) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * An unchecked index into the eight-entry player pointer array. Callers that walk all eight
 * slots do the null check themselves.
 */
void *vaGetPlayerBySlot_Metropolis(int slot)
{
    return vaPlayerStructArray_Metropolis[slot];
}

/* vaGetMissionDef  6 instructions
 * contract : (int index) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE NAME IS WRONG -- THIS RETURNS A PLAYER, NOT A MISSION DEFINITION
 *
 *     addiu $3, $0, 17664         -- 0x4500, the player stride
 *     lui   $2, 0x2f
 *     addiu $2, $2, 30656         -- 0x2f77c0, the player table base
 *     addu  $2, $4, $2
 *
 * Base and stride both match the walk in `vaGetLocalPlayerIndexForPlayer` below and the
 * fixed table `playerUpdateLocalFrame` indexes. It is `vaGetPlayerByIndex`.
 *
 * Recorded, not renamed -- the TSV and the label script are a separate pass, as with
 * `vecLengthFromPoints`.
 */
void *vaGetMissionDef_Metropolis(int index)
;

/* vaFindPlayerByHandle  17 instructions
 * contract : (int handle) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE COUNTER IS INCREMENTED BEFORE THE TEST, SO THE BOUND IS `> 7` NOT `>= 8`
 *
 * `iVar3 = iVar3 + 1` runs above the match check and the bound check is `if (7 < iVar3)`.
 * Written as a normal `for (i = 0; i < 8; i++)` the emitted comparison changes. All eight
 * slots are visited either way; the difference is in the bytes.
 */
void *vaFindPlayerByHandle_Metropolis(int handle)
;

/* vaGetLocalPlayerIndexForPlayer  17 instructions
 * contract : (unsigned char *player) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Walks the *fixed* player table -- base `0x2f77c0`, stride 17664 -- rather than the pointer
 * array, comparing addresses. So a pointer that is not in the table returns -1 even if it is
 * a valid player elsewhere.
 *
 * The loop bound is `*g_activePlayerCount`, read through a double indirection
 * (`*(int **)0x2412a0`) on every iteration, not cached.
 */
int vaGetLocalPlayerIndexForPlayer_Metropolis(unsigned char *player)
;

/* vaGuberGetObjectByMoby  11 instructions
 * contract : (void *moby) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Null-checks the moby, then dispatches through its function table's `getObject` slot. The
 * table pointer is fetched by a call rather than read inline, so a moby with no function
 * table faults inside `vaGetMobyFunctions`, not here.
 */
void *vaGuberGetObjectByMoby_Metropolis(void *moby)
;

/* vaGuberGetUID  11 instructions
 * contract : (void *moby) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The guber object's first word is its uid. Returns -1 when there is no object -- the same
 * sentinel `weaponAvailabilityMapWeaponIdToBitIndex` uses, and distinct from 0, which is a
 * legal uid.
 */
int vaGuberGetUID_Metropolis(void *moby)
;

/* vaGetFilteredDamagerGuberObject  14 instructions
 * contract : (void *moby) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE FILTER IS THE LOW NIBBLE OF BYTE 3, AND IT REJECTS NON-ZERO
 *
 * `(obj[3] & 0xf) != 0` discards the object. Byte 3 of the uid word -- so this is testing
 * the *high* byte of a big-endian uid, or a type tag packed into the uid's top bits. Either
 * way an object whose tag nibble is set is treated as no damager at all, which is what
 * `weaponPickupDamageOrProximityCallback` relies on to ignore world damage.
 */
void *vaGetFilteredDamagerGuberObject_Metropolis(void *moby)
;

/* vaFindPlayerByShortIdOrdinal  25 instructions
 * contract : (short shortId, int ordinal) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Finds the `ordinal`-th player whose short id matches, walking an eight-entry table of
 * shorts in the match setup at `+0xe0` and returning the pointer-array entry at the same
 * index.
 *
 * ## THE ORDINAL IS DECREMENTED INSIDE THE LOOP CONDITION
 *
 *     while (*psVar3 != shortId || (bVar1 = ordinal != 0, ordinal = ordinal + -1, bVar1))
 *
 * The decrement happens as a side effect of the second disjunct, so it only runs when the
 * id matched -- and it runs *before* the test decides to continue. Passing ordinal 0 returns
 * the first match; ordinal 1 the second; and the decrement never underflows because a
 * non-match short-circuits past it.
 *
 * ## The match setup is null-checked but the pointer array is not
 *
 * A null setup returns 0 early. A matching index whose pointer-array slot is null is
 * returned as-is.
 */
void *vaFindPlayerByShortIdOrdinal_Metropolis(short shortId, int ordinal)
;

/* vaMobyGetDamageFunc  22 instructions
 * contract : (unsigned char *moby, unsigned int mask, long long peek) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Fetches the moby's pending damage record from a global 64-byte slot table at `0x25fc80`,
 * indexed by a byte the moby carries at `+0xa8`.
 *
 * ## 0xff IS THE "NO SLOT" SENTINEL AND THE FUNCTION WRITES IT BACK
 *
 * When the record exists but its mask does not intersect the caller's, and `peek` is zero,
 * the slot is **released** -- `owner->+0xa8 = 0xff` -- before returning 0. So a
 * non-matching query is destructive by default, and `peek != 0` is how a caller looks
 * without consuming.
 *
 * The release writes through `*(int *)(slot + 0x38)` rather than through `moby`, even though
 * the branch above just proved they are equal. Two names for one pointer.
 *
 * ## The returned pointer is the slot base, but the index is computed from the mask offset
 *
 * `iVar1` is `index * 0x40` and the fields are read at `iVar1 + 0x25fca4` and
 * `iVar1 + 0x25fcb8`, while the return is `iVar1 + 0x25fc80`. So the mask sits at `+0x24`
 * and the owner at `+0x38` within the slot -- consistent with
 * `weaponPickupDamageOrProximityCallback` reading `+0x24` and `+0x20`.
 */
void *vaMobyGetDamageFunc_Metropolis(unsigned char *moby, unsigned int mask, long long peek)
;
