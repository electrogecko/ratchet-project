/* Moby effect state query (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *mobyGetPVarStateObject_Metropolis(Moby *m);
extern int mobyGetLinkedStateObjectValue_Metropolis(Moby *m);
extern int mobyResolveDamageSourceKind_Metropolis(Moby *source);

/* mobyEffectQueryStateValue  70 instructions
 * contract : (Moby *m, void *request) -> float, a strength in [0,1] or 0
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Ages a damage-source record, optionally re-arms it from a new source, then
 * publishes a category into a linked state object and returns a strength.
 *
 * ## Three separate expiry paths, with different limits
 *
 *   - the recorded source moby's state byte is 0xFE or 0xFD (the dead sentinels
 *     from the targeting cluster) -> clear source and timer outright
 *   - the timer reaches 0x79 (121) -> clear both
 *   - on re-arm, a timer past 0x3c (60) for kind 9, or past 0x0a (10) for any
 *     other kind, resets the timer to 1 and zeroes the strength
 *
 * So the record has a hard 121-frame life, and a shorter re-arm window that depends
 * on the damage kind -- 60 frames for kind 9, 10 for everything else. Three limits,
 * none derivable from the others.
 *
 * ## The category is chosen by the first matching flag bit
 *
 * Four bits of the request's +0x24 are tested in a fixed order -- 0x100000,
 * 0x200000, 0x400000, 0x10000000 -- publishing 1, 2, 3 or 4 into the linked state
 * object's +0x18. The order is the priority: a request with several bits set gets
 * the lowest. A fifth path, reached when none match, writes 0 instead.
 *
 * Every one of those five paths calls mobyGetLinkedStateObjectValue separately
 * rather than resolving it once, so the lookup happens exactly once per call but
 * from five different sites. Hoisting it would be correct and would change nothing
 * observable -- recorded only because the duplication is retail's, not a
 * reconstruction artifact.
 *
 * ## The strength is clamped only when it is already in range
 *
 * `f20` is clamped to 1.0 only if it is both greater than 0 and less than 1 -- the
 * `c.lt.s` pair -- and the whole clamp is skipped when the record's +0x04 is above
 * 1. A negative strength therefore passes through unclamped. Reproduced as written.
 */
float mobyEffectQueryStateValue_Metropolis(Moby *m, void *request)
{
    unsigned char *rq = (unsigned char *)request;
    unsigned char *rec = (unsigned char *)mobyGetPVarStateObject_Metropolis(m);
    float strength = 0.0f;
    unsigned char *linked;
    unsigned int flags;

    if (rec == 0) {
        return 0.0f;
    }

    {
        Moby *source = *(Moby **)(rec + 0x18);

        if (source != 0) {
            unsigned char state = *((unsigned char *)source + 0x20);

            if (state == 0xFE || state == 0xFD) {
                *(short *)(rec + 0x1C) = 0;
                *(void **)(rec + 0x18) = 0;
            }
        }
    }

    if (*(short *)(rec + 0x1C) != 0) {
        *(unsigned short *)(rec + 0x1C) = *(unsigned short *)(rec + 0x1C) + 1;
        if (*(short *)(rec + 0x1C) >= 0x79) {
            *(void **)(rec + 0x18) = 0;
            *(short *)(rec + 0x1C) = 0;
        }
    }

    if (request == 0) {
        return 0.0f;
    }

    if (*(void **)(rq + 0x20) != 0) {
        strength = *(float *)(rq + 0x2C);

        if (*(void **)(rec + 0x18) != *(void **)(rq + 0x20)) {
            *(void **)(rec + 0x18) = *(void **)(rq + 0x20);
            rec[0x17] = (unsigned char)mobyResolveDamageSourceKind_Metropolis(
                *(Moby **)(rq + 0x20));
            *(short *)(rec + 0x1C) = 1;
        } else {
            int window = (rq[0x28] == 9) ? 0x3C : 0x0A;

            if (*(short *)(rec + 0x1C) < window) {
                strength = 0.0f;
                *(short *)(rec + 0x1C) = 1;
            }
        }
    }

    if ((float)*(short *)(rec + 0x04) <= 1.0f
        && 0.0f < strength && strength < 1.0f) {
        strength = 1.0f;
    }

    flags = *(unsigned int *)(rq + 0x24);
    linked = (unsigned char *)mobyGetLinkedStateObjectValue_Metropolis(m);

    if (flags & 0x00100000) {
        if (linked != 0) { linked[0x18] = 1; }
    } else if (flags & 0x00200000) {
        if (linked != 0) { linked[0x18] = 2; }
    } else if (flags & 0x00400000) {
        if (linked != 0) { linked[0x18] = 3; }
    } else if (flags & 0x10000000) {
        if (linked != 0) { linked[0x18] = 4; }
    } else if (linked != 0) {
        linked[0x18] = 0;
    }

    return strength;
}
