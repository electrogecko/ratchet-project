/* Moby path following, class copying and anim timing (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *mobyAttitudeGetController_Metropolis(void *owner);
extern int polylineTestCrossesScanline_Metropolis(float *point, void *pts, int count);
extern int pathProjectPointToIndexedPolyline_Metropolis(int index, float *point,
                                                        void *out, float bias);
extern void **g_mobyPathPolylines;   /* 0x28fe00 */

/* mobyAttitudeCheckPathToIndexedTarget  33 instructions
 * contract : (Moby *m) -> int, 1 when the path to the controller's target is clear
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Two tests in series, and the polarity of the second is inverted relative to the
 * first: the scanline crossing must SUCCEED and the projection must return ZERO.
 * Only that combination returns 1.
 *
 * Every failing path sets bit 0 of controller +0x9c before returning 0 -- including
 * the projection failure, which reaches the same store through a branch-likely.
 * The two early returns (no controller, target index -1) do NOT set it, so the bit
 * means "a path test ran and failed" rather than "no path".
 *
 * The point tested is `m + 0x10`, i.e. `position`, passed as a bare float pointer.
 */
int mobyAttitudeCheckPathToIndexedTarget_Metropolis(Moby *m)
{
    unsigned char *ctl = (unsigned char *)mobyAttitudeGetController_Metropolis(m);
    int index;
    void *poly;

    if (ctl == 0) {
        return 0;
    }
    index = *(int *)(ctl + 0x3C);
    if (index == -1) {
        return 0;
    }

    poly = g_mobyPathPolylines[index];
    if (polylineTestCrossesScanline_Metropolis(m->position,
                                               (char *)poly + 0x10,
                                               *(int *)poly) != 0) {
        void *scratch[4];

        if (pathProjectPointToIndexedPolyline_Metropolis(
                *(int *)(ctl + 0x3C), m->position, scratch,
                *(float *)ctl) == 0) {
            return 1;
        }
    }

    *(unsigned int *)(ctl + 0x9C) |= 1;
    return 0;
}

/* Two parallel tables: an oClass-to-index byte map, and the class records it
 * indexes. Both are addressed by adding the oClass directly, so the first is a
 * byte per class. */
extern unsigned char g_mobyOClassIndexMap[];   /* 0x26e850 */
extern void **g_mobyClassRecords;              /* 0x26de00 */

/* mobyCopyClassSequenceFieldsFromOClass  44 instructions
 * contract : (int dstOClass, int srcOClass) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Copies six scalar fields and a variable-length sequence pointer array from one
 * class record to another, resolving both through the oClass index map.
 *
 * The array length is `src[+0x0c]`, which is also one of the copied bytes -- so the
 * destination's count is updated before the array is walked, and both then agree.
 *
 * The count is **re-read from the source on every iteration**, the same shape as
 * mobyVisualCloneDeleteSlots. Nothing in this loop can change it, so here it is
 * harmless; recorded because hoisting it is the natural tidy-up and the two
 * functions should be treated alike.
 *
 * A no-op when the two oClasses are equal, tested before anything is resolved.
 */
void mobyCopyClassSequenceFieldsFromOClass_Metropolis(int dstOClass, int srcOClass)
{
    unsigned char *src;
    unsigned char *dst;
    int i;

    if (dstOClass == srcOClass) {
        return;
    }

    src = (unsigned char *)g_mobyClassRecords[g_mobyOClassIndexMap[srcOClass]];
    dst = (unsigned char *)g_mobyClassRecords[g_mobyOClassIndexMap[dstOClass]];

    dst[0x0C] = src[0x0C];
    dst[0x0A] = src[0x0A];
    dst[0x0D] = src[0x0D];
    *(int *)(dst + 0x18) = *(int *)(src + 0x18);
    *(int *)(dst + 0x1C) = *(int *)(src + 0x1C);
    *(int *)(dst + 0x28) = *(int *)(src + 0x28);

    for (i = 0; i < src[0x0C]; i++) {
        *(void **)(dst + 0x48 + i * 4) = *(void **)(src + 0x48 + i * 4);
    }
}

extern int mobyGetLinkedStateObjectValue_Metropolis(Moby *m);
extern float effectMotionDistanceToAnchor_Metropolis(float *position);
extern int g_mobyLimitEffectUseDistance;   /* %gp_rel 0x1d72ac */

/* mobyAttitudeShouldEmitLimitEffect  40 instructions
 * contract : (Moby *m, void *other) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the value from mobyGetLinkedStateObjectValue is used as a POINTER here
 *            (its +0x40 is read). That function was reconstructed earlier with an
 *            `int` return, which is numerically identical but understates what the
 *            value is. Recorded rather than changed, since the retail function
 *            genuinely returns a word and only its callers give it a type.
 *
 * Emits when the moby is past a limit, where "past" is measured two different ways
 * depending on a global: either the distance from the anchor, or the moby's own
 * +0x18, each compared against the state object's +0x40 minus 0.5.
 *
 * Both branches subtract the same 0.5f margin, so the constant is a hysteresis band
 * rather than part of either measurement.
 */
int mobyAttitudeShouldEmitLimitEffect_Metropolis(Moby *m, void *other)
{
    unsigned char *p = (unsigned char *)m;
    unsigned char *state;

    if (*(float *)(p + 0x18) <= *(float *)((char *)other + 0x90)) {
        return 0;
    }

    state = (unsigned char *)mobyGetLinkedStateObjectValue_Metropolis(m);
    if (state == 0) {
        return 0;
    }

    if (g_mobyLimitEffectUseDistance != 0) {
        float d = effectMotionDistanceToAnchor_Metropolis((float *)(p + 0x10));

        return d < *(float *)(state + 0x40) - 0.5f;
    }
    return *(float *)(p + 0x18) < *(float *)(state + 0x40) - 0.5f;
}

extern void *g_playerSlots[8];   /* 0x2494a0 */
extern void mobyResolvePackedPathVector_Metropolis(void *moby, float *out);
extern float vaFastArcTan_Metropolis(float dx, float dy);
extern float vaFastCosf_Metropolis(float a);
extern float vaFastSinf_Metropolis(float a);
extern float g_mobyPathDirection[3];   /* 0x28f860 */

#define PLAYER_MOBY 0x2524

/* mobyUpdatePlayerPathDirectionGlobals  40 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Publishes a direction vector derived from player 0's path heading. When there is
 * no player or no player moby, it falls back to a fixed vector rather than leaving
 * the globals stale.
 *
 * ## The output is a near-unit vector tilted almost straight down
 *
 * The heading's cosine and sine are each scaled by 0.14 (0x3E0F5C29) and the third
 * component is fixed at -0.99 (0xBF7D70A4). Those square to
 * 0.0196 + 0.0196 + 0.9801 = 1.019 -- near enough to unit length that this is a
 * direction, not a displacement, and its steep downward tilt is consistent with a
 * light or shadow direction that swings slightly with the player's heading.
 *
 * The same -0.99 is the fallback's third component, so the no-player case is
 * "straight down, no swing" rather than a zero vector.
 *
 * Note the store to the first component uses the raw `lui` base with a negative
 * displacement that lands back on the array start -- an addressing artifact, not a
 * separate global.
 */
void mobyUpdatePlayerPathDirectionGlobals_Metropolis(void)
{
    unsigned char *player = (unsigned char *)g_playerSlots[0];
    float packed[3];
    float heading;

    if (player != 0 && *(void **)(player + PLAYER_MOBY) != 0) {
        mobyResolvePackedPathVector_Metropolis(*(void **)(player + PLAYER_MOBY),
                                               packed);
    } else {
        packed[0] = 0.0f;
        packed[1] = 0.0f;
        packed[2] = -0.99f;
    }

    heading = vaFastArcTan_Metropolis(packed[0], packed[1]);

    g_mobyPathDirection[0] = vaFastCosf_Metropolis(heading) * 0.14f;
    g_mobyPathDirection[1] = vaFastSinf_Metropolis(heading) * 0.14f;
    g_mobyPathDirection[2] = -0.99f;
}

extern float mobyAnimGetScaledFrameTime_Metropolis(Moby *m);

/* mobyAnimCrossedScaledFrameTime  46 instructions
 * contract : (Moby *m, float t) -> int, 1 when the animation crossed time t during
 *            this frame's advance
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Answers "did the playhead pass t this frame", which is how frame-triggered events
 * fire exactly once regardless of frame rate.
 *
 * ## Three details that matter
 *
 * It returns 0 immediately unless +0x42 == +0x43, i.e. the current and target
 * sequence agree. A sequence change in flight suppresses all crossings, which is
 * what stops a transition firing the new sequence's events at the old playhead.
 *
 * The comparison is done in **fixed point**: each time is multiplied by 4096
 * (0x45800000), 0.5 is added, and the result truncated with `cvt.w.s`. Adding 0.5
 * before a truncating convert is round-to-nearest for positive values. Comparing
 * the floats directly would differ at the boundary, which for an event trigger is
 * precisely the case that matters.
 *
 * The window is `[current - delta/2, current]`, and the comparison direction flips
 * on the SIGN of the frame delta at +0x48 -- so reverse playback is handled by
 * swapping the operands rather than by a separate path. A reconstruction that
 * assumed forward playback would silently never fire events when running backwards.
 */
int mobyAnimCrossedScaledFrameTime_Metropolis(Moby *m, float t)
{
    unsigned char *p = (unsigned char *)m;
    float current, delta, lower;
    int tFixed, currentFixed, lowerFixed;

    if (p[0x42] != p[0x43]) {
        return 0;
    }

    current = mobyAnimGetScaledFrameTime_Metropolis(m);
    delta = *(float *)(p + 0x48);
    lower = current - delta * 0.5f;

    tFixed       = (int)(t * 4096.0f + 0.5f);
    currentFixed = (int)(current * 4096.0f + 0.5f);
    lowerFixed   = (int)(lower * 4096.0f + 0.5f);

    if (delta < 0.0f) {
        if (currentFixed < tFixed) {
            return 0;
        }
        return !(tFixed < lowerFixed);
    }
    if (tFixed < currentFixed) {
        return 0;
    }
    return !(lowerFixed < tFixed);
}
