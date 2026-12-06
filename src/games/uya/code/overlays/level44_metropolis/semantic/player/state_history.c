/* Player state history search and weapon-effect layer flags (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int playerGetAnimAimPitchOverride_Metropolis(const unsigned char *p,
                                                    int state, float *out);

/* Two obfuscated-field stores are used here, with different parameters.
 *
 *   store A  0x3b6fe0  stride 255  step 5  -- the history COUNT at +0x1a04
 *   store C  0x3a08a8  stride 193  step 5  -- every history ENTRY and DURATION
 *
 * Store C is new; it brings the family to three stores and four parameter sets.
 * See decomp_notes/player_cluster_progress.md for the full table.
 */
extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */
extern unsigned char g_obfStoreC[];   /* 0x3a08a8 */

#define OBF_STEP 5

/* The player's state history, eight entries deep, three parallel byte arrays:
 *
 *   +0x19ec  primary state ids     (obfuscated, store C)
 *   +0x19f4  secondary state ids   (obfuscated, store C)
 *   +0x19fc  durations             (obfuscated, store C)
 *   +0x1a04  live entry count      (obfuscated, store A)
 *
 * Every byte of it is individually obfuscated -- twenty-five fields, each with its
 * own marker and its own scatter. That is why a nine-line search compiles to 492
 * bytes.
 */
#define P_HIST_PRIMARY   0x19EC
#define P_HIST_SECONDARY 0x19F4
#define P_HIST_DURATION  0x19FC
#define P_HIST_COUNT     0x1A04
#define P_HIST_ELAPSED   0x02F0

#define P_LAYER_MARKER   0x1A17   /* obfuscated, store A, stride 255, step 3, divide */
#define P_LAYER_SUPPRESS 0x1A0B
#define P_LAYER_SLOTS    0x0748
#define P_SWITCH_BUSY    0x0754

static unsigned int decodeA5(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += OBF_STEP) {
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

static unsigned int decodeC5(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += OBF_STEP) {
        buf[i] = g_obfStoreC[((row + step) & 7) * 193 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

static unsigned int decodeA3Div(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    unsigned int hi;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

/* playerRecentPrimaryStateHistoryContains  123 instructions
 * contract : (const unsigned char *p, int state, int window) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Walks the state history backwards in time, accumulating durations, and reports
 * whether `state` occurs within `window` ticks of now.
 *
 * ## A third obfuscation store, with a third stride
 *
 * The count comes from store A at stride 255; every history byte comes from a
 * **different store at 0x3a08a8 with stride 193**. Both use step 5. So a single
 * function reads two stores with two strides -- and the 193 is visible only as a
 * `mult` by a register holding 193, where the 255 cases appear as `sll 8` minus
 * itself. Reading the shift form and assuming it everywhere would misdecode the whole
 * history.
 *
 * ## The count is re-decoded every iteration
 *
 * Forty instructions of gather, per loop pass, to re-read a value nothing modifies.
 * That is the compiler declining to hoist an inline expansion, and it is why a
 * nine-line search is 492 bytes.
 *
 * ## The elapsed accumulator starts non-zero
 *
 * `+0x2f0` seeds it -- time already spent in the *current* state -- and each entry's
 * duration is added after that entry is tested. So the window covers "now, plus every
 * completed state back until the budget runs out", and the current state is charged
 * before any history is examined.
 *
 * ## The budget test is checked before the entry, not after
 *
 * `window < elapsed` returns 0 at the top of each pass. So an entry sitting exactly
 * at the boundary is still tested; it is the *next* one that is refused. Moving the
 * test after the comparison would drop one entry.
 */
int playerRecentPrimaryStateHistoryContains_Metropolis(const unsigned char *p,
                                                       int state, int window)
{
    int elapsed = *(const int *)(p + P_HIST_ELAPSED);
    int i = 0;

    for (;;) {
        if (!(i < (int)decodeA5(p + P_HIST_COUNT))) {
            return 0;
        }
        if (window < elapsed) {
            return 0;
        }
        if ((int)decodeC5(p + P_HIST_PRIMARY + i) == state) {
            return 1;
        }
        elapsed += (int)decodeC5(p + P_HIST_DURATION + i);
        i++;
    }
}

/* playerRecentSecondaryStateHistoryContains  123 instructions
 * contract : (const unsigned char *p, int state, int window) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Byte-for-byte the primary version with one constant changed: the entry array is
 * `+0x19f4` rather than `+0x19ec`. Both share the duration array at `+0x19fc` and
 * the count at `+0x1a04`.
 *
 * So the two histories are not independent records -- they are two columns of one
 * table, advanced together and timed by one duration column. A caller asking about
 * secondary states gets the same time window as one asking about primary ones, which
 * would not follow if each had its own durations.
 */
int playerRecentSecondaryStateHistoryContains_Metropolis(const unsigned char *p,
                                                         int state, int window)
{
    int elapsed = *(const int *)(p + P_HIST_ELAPSED);
    int i = 0;

    for (;;) {
        if (!(i < (int)decodeA5(p + P_HIST_COUNT))) {
            return 0;
        }
        if (window < elapsed) {
            return 0;
        }
        if ((int)decodeC5(p + P_HIST_SECONDARY + i) == state) {
            return 1;
        }
        elapsed += (int)decodeC5(p + P_HIST_DURATION + i);
        i++;
    }
}

/* playerGetWeaponEffectAnimLayerFlags  124 instructions
 * contract : (const unsigned char *p, int slot, int state) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Returns one of 0, 1, 32 or 64 -- a small flag set describing how a weapon effect
 * layer should be driven for a given slot and state.
 *
 * ## The same field is decoded twice, with the same parameters
 *
 * `+0x1a17` at store A, stride 255, step 3, with the divide layer -- once to test
 * against zero and again to test against 2. Two full forty-instruction gathers of one
 * unchanging byte, which is most of the function's 496 bytes. The two
 * `...ForAnim7e90` wrappers do the same thing three times; this is the same compiler
 * behaviour at a different arity.
 *
 * ## Only the low byte of the divide result is used
 *
 * `lbu` on the stack slot both times, as in `playerUpdateForwardProbe`. So the divide
 * layer's upper bits are discarded for this field.
 *
 * ## Five ways to reach 64, and then 64 can become 1
 *
 * A decoded value of 2, a `state` of 40, a null layer at `+0x748 + slot*4`, that
 * layer's `+0x23` not being 50, or `+0x754` being non-zero -- each sets 64 through a
 * branch-likely delay slot. Then, still holding 64, a `state` of 23 or more turns it
 * into **1**.
 *
 * So 64 is not a terminal answer: it is the value carried into a second decision. A
 * reconstruction that returned early on any of those five would lose the `>= 23`
 * downgrade entirely.
 *
 * ## Zero becomes 32 only when the pitch override declines
 *
 * `playerGetAnimAimPitchOverride` is called unconditionally at the end -- its float
 * output is written to a stack slot nothing reads -- and a **zero** return converts a
 * flags value of 0 into 32. So the call is made for its predicate, and the scratch
 * float exists only because the callee requires somewhere to write.
 */
int playerGetWeaponEffectAnimLayerFlags_Metropolis(const unsigned char *p, int slot,
                                                   int state)
{
    float scratch;
    int flags = 0;

    if (decodeA3Div(p + P_LAYER_MARKER) != 0 && p[P_LAYER_SUPPRESS] == 0
        && slot != 0) {
        const unsigned char *layer;

        if ((unsigned char)decodeA3Div(p + P_LAYER_MARKER) == 2) {
            flags = 64;
        } else if (state == 40) {
            flags = 64;
        } else if ((layer = *(const unsigned char *const *)(
                        p + P_LAYER_SLOTS + slot * 4)) == 0) {
            flags = 64;
        } else if (layer[0x23] != 50) {
            flags = 64;
        } else if (*(const int *)(p + P_SWITCH_BUSY) != 0) {
            flags = 64;
        }
    }

    if (flags != 0 && state >= 23) {
        flags = 1;
    }

    scratch = 0.0f;
    if (playerGetAnimAimPitchOverride_Metropolis(p, state, &scratch) == 0
        && flags == 0) {
        flags = 32;
    }
    return flags;
}
