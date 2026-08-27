/* Moby effect-handle records (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

/* Records at 0x3a1980 with a stride of 0xa430 = 42,032 bytes each. That is very
 * large for a record, so the pair below is almost certainly reaching into a big
 * per-slot arena rather than a small table -- but only two fields are ever
 * touched, so nothing here describes the layout beyond them:
 *
 *   +0x04   a handle, compared for equality
 *   +0x20   the start of whatever the caller actually wants
 *
 * The stride is recorded rather than named. Naming a 42 KB structure from two
 * field accesses would be inventing it.
 */
extern unsigned char g_mobyEffectHandleRecords[];   /* 0x3a1980 */

#define MOBY_EFFECT_RECORD_STRIDE 0xA430

/* mobyValidateOClassEffectHandle  9 instructions
 * contract : (int handle, int index) -> int, 1 when the record at index carries
 *            this handle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `index` is not bounds-checked, and with a 42 KB stride a wrong index
 *            reaches a long way. Not recorded as a hazard: no caller has been
 *            read, so whether an out-of-range index can arrive here is entirely
 *            unknown -- and per the hazard rules, a hazard asserts the original is
 *            dangerous rather than merely unguarded. This is the weaker claim.
 * note     : the classic generation-handle test -- store an id beside the slot and
 *            compare, so a stale index is detected rather than trusted. Same shape
 *            as the guber UID generation check.
 */
int mobyValidateOClassEffectHandle_Metropolis(int handle, int index)
{
    unsigned char *record = g_mobyEffectHandleRecords
                          + (unsigned int)index * MOBY_EFFECT_RECORD_STRIDE;

    return *(int *)(record + 0x04) == handle;
}

/* mobyGetOClassEffectHandleRecord  12 instructions
 * contract : (int handle, int index) -> void *, null when the handle does not
 *            match the record at index
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the checked accessor for the same records -- validate then return
 *            +0x20, or null. It repeats the comparison rather than calling
 *            mobyValidateOClassEffectHandle, so the two are independent
 *            implementations of one test. That they agree exactly is a small
 *            cross-check on both.
 */
void *mobyGetOClassEffectHandleRecord_Metropolis(int handle, int index)
{
    unsigned int offset = (unsigned int)index * MOBY_EFFECT_RECORD_STRIDE;
    unsigned char *record = g_mobyEffectHandleRecords + offset;

    if (*(int *)(record + 0x04) != handle) {
        return 0;
    }
    return g_mobyEffectHandleRecords + 0x20 + offset;
}

/* 256 words at 0x261028. */
extern unsigned int g_mobyTrackedOverflowTable[256];   /* 0x261028 */

/* mobyClearTrackedOverflowTable  12 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : clears BACKWARDS, from the last word down, with the loop condition
 *            `bgez` on a counter running 255 -> -1. So it writes 256 words, and
 *            the terminating value is negative rather than zero -- an off-by-one
 *            in either direction is easy to introduce when normalising this to a
 *            forward loop, which is why the count is stated explicitly here.
 * note     : the loop body carries two `nop`s that serve no visible purpose. Not
 *            the calibrated-delay pattern from guberEventSpinDelay -- there is a
 *            real store here and the loop does work. Most likely scheduling or
 *            alignment padding. Recorded so nobody reads significance into it.
 */
void mobyClearTrackedOverflowTable_Metropolis(void)
{
    int i;

    for (i = 255; i >= 0; i--) {
        g_mobyTrackedOverflowTable[i] = 0;
    }
}

extern int colorPulseStepPhaseAndLerp_Metropolis(
    float phaseStep, float *phase, int color0, int color1);
extern void mobyColorPulseQueuePush_Metropolis(void);   /* see the note below */
extern unsigned char g_mobyColorPulseDefaultTable[];    /* 0x242ab0 */

/* mobyColorPulseQueuePushDefault  9 instructions
 * contract : (Moby *m, int a, int b, const float *pos, float scale) -> void,
 *            forwarded unchanged, plus a sixth argument supplied in $t0
 * confidence: high on what it does; the forwarded arguments are typed from one
 *            call site, so the names are provisional
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : this is a default-argument wrapper -- it sets $t0 to a table address
 *            and tail-calls, touching none of $a0..$a3 or $f12. The C below
 *            expresses the INTENT, not the register moves.
 * note     : the EE ABI passes integer arguments in $4..$11, so $t0 is the fifth
 *            INTEGER argument. Same convention mobySetPackedPathColorWord relies on.
 *
 * UPDATE: the parameters were originally left unnamed because no call site had been
 * read. `mobyAttitudeEvaluateLimitsAndAnimation` supplies them:
 * `(m, 0, 0x10000, &m->pos, 255.0f)`. The float in `$f12` is what makes the count
 * ambiguous from the callee alone -- floats are assigned their own registers, so a
 * five-argument call can leave only four integer registers set and look like four.
 */
void mobyColorPulseQueuePushDefault_Metropolis(Moby *m, int a, int b,
                                               const float *pos, float scale)
{
    /* mobyColorPulseQueuePush(m, a, b, pos, scale, g_mobyColorPulseDefaultTable); */
    mobyColorPulseQueuePush_Metropolis();
}

/* mobySetPulsedBlendColor  13 instructions
 * contract : (phaseStep,Moby *m,float *phase,int color0,int color1) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : stores the result at moby +0x78, which falls inside horizon's unnamed
 *            unk_78[6]. A word there is consistent with the hole (+0x78..+0x7d)
 *            and with `color` at +0x7e, so this narrows the hole without
 *            contradicting anything. Not promoted into the shared header on one
 *            writer.
 */
void mobySetPulsedBlendColor_Metropolis(
    float phaseStep, void *moby, float *phase, int color0, int color1)
{
    *(int *)((char *)moby + 0x78) = colorPulseStepPhaseAndLerp_Metropolis(
        phaseStep, phase, color0, color1);
}

/* mobyDecrementPackedTimerByte  14 instructions
 * contract : (unsigned int *packed, int amount) -> int, 1 when the timer reached
 *            zero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A countdown stored in the TOP byte of a packed word, decremented and clamped at
 * zero, with the low 24 bits preserved.
 *
 * Two details that a casual reading loses:
 *
 * The byte is extracted with `sra`, i.e. **signed**, so a stored value above 0x7f
 * reads as negative and the clamp fires immediately. Whether that is intended is
 * not established; it is reproduced because an unsigned extraction would behave
 * differently for exactly half the value range.
 *
 * The clamp is `movz` against `-1 < v0`, so the result is forced to zero when the
 * subtraction goes negative -- it never wraps. The return value is then "did it
 * land on zero", which is true both when it arrived exactly and when it was
 * clamped.
 */
int mobyDecrementPackedTimerByte_Metropolis(unsigned int *packed, int amount)
{
    unsigned int word = *packed;
    int remaining = (int)word >> 24;   /* signed, deliberately */

    remaining -= amount;
    if (remaining < 0) {
        remaining = 0;
    }

    *packed = (word & 0x00FFFFFFu) | ((unsigned int)remaining << 24);
    return remaining == 0;
}
