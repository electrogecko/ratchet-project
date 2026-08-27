/* Moby state flags and guber linkage (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaGuberGetObjectByUID_Metropolis(unsigned int uid);

/* Bit 0 of the flag byte at +0x3e past pParent. horizon leaves +0xbc..+0xbf
 * unnamed; this cluster and guberMobyChooseNextMaster together show +0xbe is a
 * flags byte with at least three bits in use:
 *
 *   bit 0  state-entry latch, test-and-set here
 *   bit 3  read by guberMobyChooseNextMaster to gate a scoring penalty
 *   bit 4  read by guberMobyChooseNextMaster to gate the other penalty
 *
 * Not promoted into uya_overlay_types.h yet -- three bits of one byte inside a
 * four-byte hole is not enough to name the byte, and a wrong name there is
 * inherited by every shelf that includes the header.
 */
#define MOBY_FLAG_BYTE_OFFSET 0xBE
#define MOBY_FLAG_STATE_ENTERED 0x01

/* mobyConsumeStateEntryLatch  10 instructions
 * contract : (Moby *m) -> int, 1 the first time and 0 afterwards
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A test-and-set on bit 0: returns 1 and sets the bit if it was clear, returns 0
 * and writes nothing if it was already set. "Has this state been entered yet?",
 * answered once.
 *
 * The store sits in the `jr $ra` delay slot on the taken path only, so the byte is
 * written exactly when the function returns 1. Reading it as an unconditional
 * store would be wrong in the case that matters -- repeated calls would keep
 * rewriting the byte, which is harmless here but would be a real difference if
 * anything ever watched that address.
 */
int mobyConsumeStateEntryLatch_Metropolis(Moby *m)
{
    unsigned char *flags = (unsigned char *)m + MOBY_FLAG_BYTE_OFFSET;

    if (*flags & MOBY_FLAG_STATE_ENTERED) {
        return 0;
    }
    *flags |= MOBY_FLAG_STATE_ENTERED;
    return 1;
}

/* mobyGetDamagerFromUid90  10 instructions
 * contract : (Moby *m) -> void *, null when m is null
 * confidence: high on the instructions, LOW on what +0x90 holds
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : **two sources disagree about the type of Moby +0x90 and this
 *            reconstruction cannot settle it.**
 *
 *            - `guberMobyAttachToMoby` is a byte-exact linked shelf and writes a
 *              GuberMobyObject POINTER there: `*(void**)(moby + 144) = object`.
 *              Its call site in guberMobyCreateDynamicFromUID confirms the
 *              argument order. horizon independently names the field
 *              `struct GuberMoby *`.
 *            - this function loads +0x90 with a single `lw` and passes the value
 *              straight to vaGuberGetObjectByUID, which unambiguously takes a UID:
 *              it extracts family from bits 24-27, index from bits 0-11, and
 *              indexes the same stride and base arrays the guber cluster
 *              established.
 *
 *            One load, not two, so it is not dereferencing the pointer to reach a
 *            uid inside it. Passing a pointer where a UID is expected would make
 *            GetObjectByUID read family and index out of an address.
 *
 *            This is NOT recorded as a hazard. Per
 *            .agents/rules/hazard_annotations.md, a hazard asserts the
 *            reconstruction is right and the original is dangerous; here the more
 *            likely explanation is that one of the two readings is wrong, and
 *            saying which would be guessing.
 *
 *            It is not dead code -- the symbol appears in the level vtable at
 *            slot 8 for several classes, so something calls it. There are no
 *            direct `jal` callers in this overlay, which is why the call site
 *            cannot be inspected to settle the question.
 *
 *            RESOLVED -- see semantic/moby/owner.c. The answer is "both".
 *            mobyResolveOwningPlayerAndHandle writes moby +0x90 = player +0x00,
 *            and the player structure begins with a GuberObject header (its +0x14
 *            is the function table, and guber family 0 is the player), so player
 *            +0x00 is a uidWord. The field is OVERLOADED: a GuberMobyObject
 *            pointer when guberMobyAttachToMoby writes it, an owning player's UID
 *            when the resolver does. Disambiguation is per class, through the
 *            vtable -- this function occupies slot 8 for the classes that use the
 *            UID sense. Nothing checks at runtime.
 *
 *            So this reconstruction is correct as written, and the risks note
 *            above is history.
 *
 * Reconstructed exactly as written, with the field spelled as the raw offset
 * rather than as either candidate name, so the file does not silently take a side.
 */
void *mobyGetDamagerFromUid90_Metropolis(Moby *m)
{
    if (m == 0) {
        return 0;
    }
    return vaGuberGetObjectByUID_Metropolis(*(unsigned int *)((char *)m + 0x90));
}

/* Single global slot holding one cached moby position, at 0x2487d0. Quadword
 * aligned and quadword accessed -- 16 bytes, which is exactly Moby.position[4].
 * That the compiler used `lq`/`sq` here is independent confirmation of horizon's
 * position field: a 128-bit access only makes sense on a 16-byte aligned member of
 * that width. */
extern float g_mobyAttitudePositionCache[4];   /* 0x2487d0 */

/* mobyAttitudeCacheMobyPosition  5 instructions
 * contract : (Moby *m, void *unused) -> void. Caller must pair this with a
 *            matching mobyAttitudeLoadCachedMobyPosition before any other code
 *            caches a position.
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the second parameter is set by the caller and never read by the
 *            callee. Declared as one argument here at first; the prototype-arity
 *            check in verify_level44_metropolis.py caught it, having seen the
 *            caller in vaModeRequestChange load both $a0 and $a1 immediately
 *            before the jal. The restore half takes one argument, so the pair is
 *            genuinely asymmetric rather than sharing a signature.
 *
 * There is exactly ONE slot, so this is a save/restore pair around a temporary
 * move, not a stack. Nesting two saves loses the outer one.
 *
 * That is a precondition rather than a defect, and is recorded on the contract
 * line rather than as a hazard -- per .agents/rules/hazard_annotations.md, a
 * function that documents what it requires is not unsafe. Whether every caller
 * honours it is a separate question and has not been checked.
 */
void mobyAttitudeCacheMobyPosition_Metropolis(Moby *m, void *unused)
{
    (void)unused;
    g_mobyAttitudePositionCache[0] = m->position[0];
    g_mobyAttitudePositionCache[1] = m->position[1];
    g_mobyAttitudePositionCache[2] = m->position[2];
    g_mobyAttitudePositionCache[3] = m->position[3];
}

/* mobyAttitudeLoadCachedMobyPosition  5 instructions
 * contract : (Moby *m) -> void; see the caching half above
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
void mobyAttitudeLoadCachedMobyPosition_Metropolis(Moby *m)
{
    m->position[0] = g_mobyAttitudePositionCache[0];
    m->position[1] = g_mobyAttitudePositionCache[1];
    m->position[2] = g_mobyAttitudePositionCache[2];
    m->position[3] = g_mobyAttitudePositionCache[3];
}

/* mobyResolveAnimSeqIdOrCurrent  5 instructions
 * contract : (void *unused, Moby *m, int seqId) -> int
 * confidence: high on the instructions
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : this reads Moby +0xa9, which horizon names `standardDeathCalled`.
 *            The value is substituted for a sequence id when the caller passes
 *            the sentinel 0xFF, so it is being used as an animation sequence
 *            number, not as a boolean. Either horizon's name is wrong for this
 *            game or the substitution is. Recorded as a conflict; the field is not
 *            renamed in the shared header on the strength of one function.
 * note     : the first parameter is never touched. So is the first parameter of
 *            mobyHasOClass18ab below -- two functions in this batch ignore
 *            argument one, which suggests a shared calling convention (a context
 *            or `self` pointer) rather than two independent oversights.
 * note     : `beql` -- the load happens only when the sentinel matches, so an
 *            unconditional read would touch +0xa9 on every call.
 */
int mobyResolveAnimSeqIdOrCurrent_Metropolis(void *unused, Moby *m, int seqId)
{
    (void)unused;
    if (seqId == 0xFF) {
        seqId = *((unsigned char *)m + 0xA9);
    }
    return seqId;
}

/* mobyHasOClass18ab  8 instructions
 * contract : (void *unused, Moby *m) -> int, 1 when m->oClass == 0x18ab
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : reads oClass at +0xaa with `lh` -- signed, and 0x18ab is positive, so
 *            the comparison is unaffected. Confirms the [verified] oClass offset
 *            in uya_overlay_types.h from a second function.
 */
int mobyHasOClass18ab_Metropolis(void *unused, Moby *m)
{
    (void)unused;
    if (m == 0) {
        return 0;
    }
    return m->oClass == 0x18AB;
}
