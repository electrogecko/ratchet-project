/* Composite widget creators, frame-container variadics, centred text, orbit particle
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int uiEnsureTextWidget64_Metropolis(int widgetId);
extern int vaWidgetSetText_Metropolis(int widgetId, void *text);
extern int vaWidgetSetColor_Metropolis(int widgetId, unsigned int color);
extern int vaWidgetSetScale_Metropolis(int widgetId, float sx, float sy);
extern int vaWidgetSetPosition_Metropolis(int widgetId, float x, float y);
extern int vaWidgetSetDropShadowOffset_Metropolis(int widgetId, float dx, float dy);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int widgetId, int mask, int enabled);
extern int vaAddFrameToContainer_Metropolis(int containerId, int childId);
extern void vaFontPrintFunc_Metropolis(float x, float scale, void *a, void *b, void *c,
                                       int mode);
extern int vaGetTextWidthFunc_Metropolis(float scale, void *b, void *c);
extern float angleAddWrapPi_Metropolis(float angle);
extern float angleAbsDelta_Metropolis(float angle);
extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);
extern void vaDeletePart_Metropolis(void *part);
extern void *vaAllocPart_Metropolis(int type);

extern unsigned char *g_partType08TexFrame;   /* 0x292ff8 */

/* vaCreateWidgetText  51 instructions
 * contract : (int widgetId, void *text, unsigned int color,
 *             float x, float y, float sx, float sy) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT TAKES FOUR FLOATS, NOT ONE
 *
 * The prologue saves `$f12`..`$f15` into `$f20`..`$f23` and dispatches them in pairs:
 * `vaWidgetSetScale($f14, $f15)` and `vaWidgetSetPosition($f12, $f13)`. Ghidra declares
 * `(float x, float scale, ...)` and drops the other two.
 *
 * So the position and scale setters receive **both** of their float arguments here. See the
 * ABI note in `widget_setters.c`.
 *
 * ## ALL FIVE CALLS RUN REGARDLESS OF WHETHER ANY OF THEM FAILED
 *
 * The results are combined with **bitwise** `&`, not `&&`, and every call is issued before
 * the combination. In particular `vaWidgetSetText` runs even when `uiEnsureTextWidget64`
 * returned false -- the `if (!ensured) applied = false` only suppresses the *result*, not the
 * call. Writing this with short-circuit operators would skip four calls on the failure path.
 *
 * The same no-short-circuit shape as the `vaAdd*FramesToContainer` family below and
 * `vaAddTwoFramesToContainer` in `part_updaters_and_ui.c`. It is consistent across the whole
 * UI helper layer.
 */
int vaCreateWidgetText_Metropolis(int widgetId, void *text, unsigned int color,
                                  float x, float y, float sx, float sy)
{
    int ensured = uiEnsureTextWidget64_Metropolis(widgetId);
    int applied = vaWidgetSetText_Metropolis(widgetId, text);
    int colorOk;
    int scaleOk;
    int posOk;

    if (!ensured) {
        applied = 0;
    }
    colorOk = vaWidgetSetColor_Metropolis(widgetId, color);
    scaleOk = vaWidgetSetScale_Metropolis(widgetId, sx, sy);
    posOk = vaWidgetSetPosition_Metropolis(widgetId, x, y);

    return applied & (colorOk != 0) & (scaleOk != 0) & (posOk != 0);
}

/* vaCreateWidgetDropShadowText  32 instructions
 * contract : (int widgetId, void *text, unsigned int color,
 *             float x, float y, float sx, float sy, float dx, float dy) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## SIX FLOATS: FOUR FORWARDED, TWO ITS OWN
 *
 * It saves `$f16`/`$f17` before calling `vaCreateWidgetText` -- which consumes `$f12`..`$f15`
 * -- and then passes the saved pair to `vaWidgetSetDropShadowOffset`. So the FP argument
 * registers are in use up to `$f17` here, six floats deep.
 *
 * ## The drop shadow is flag `0x40` -- the same bit `vaWidgetSetLocalFlag40` sets
 *
 * So that generic-sounding setter is the drop-shadow toggle, reached here through
 * `vaWidgetSetFrameContainerFlags` instead. Two paths to one bit.
 */
int vaCreateWidgetDropShadowText_Metropolis(int widgetId, void *text, unsigned int color,
                                            float x, float y, float sx, float sy,
                                            float dx, float dy)
{
    int base = vaCreateWidgetText_Metropolis(widgetId, text, color, x, y, sx, sy);
    int offsetOk = vaWidgetSetDropShadowOffset_Metropolis(widgetId, dx, dy);
    int flagOk = vaWidgetSetFrameContainerFlags_Metropolis(widgetId, 0x40, 1);

    return (base && offsetOk != 0) && flagOk != 0;
}

/* vaAddFiveFramesToContainer  44 instructions
 * contract : (int containerId, int c0, int c1, int c2, int c3, int c4) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the fourth and fifth child ids arrive in `$t0` and `$t1`; Ghidra reports them
 *            as `in_t0`/`in_t1` and drops them from the signature
 *
 * ## THE FAMILY RUNS TWO, THREE, FIVE AND SIX -- THERE IS NO FOUR
 *
 * `vaAddTwoFramesToContainer`, `vaAddThreeFramesToContainer`, this, and
 * `vaAddSixFramesToContainer`. Whatever needed four children was expressed some other way.
 *
 * Past the third child the ids spill into `$t0`, `$t1`, `$t2` -- the same extended-register
 * ABI that carries float arguments in `weaponRewardCreateChildEffect1b1e`. All five calls run
 * unconditionally; see `vaAddTwoFramesToContainer`'s note.
 */
int vaAddFiveFramesToContainer_Metropolis(int containerId, int c0, int c1, int c2, int c3,
                                          int c4)
{
    int ok0 = vaAddFrameToContainer_Metropolis(containerId, c0);
    int ok1 = vaAddFrameToContainer_Metropolis(containerId, c1);
    int ok2 = vaAddFrameToContainer_Metropolis(containerId, c2);
    int ok3 = vaAddFrameToContainer_Metropolis(containerId, c3);
    int ok4 = vaAddFrameToContainer_Metropolis(containerId, c4);

    return (((ok0 != 0 && ok1 != 0) && ok2 != 0) && ok3 != 0) && ok4 != 0;
}

/* vaAddSixFramesToContainer  52 instructions
 * contract : (int containerId, int c0, int c1, int c2, int c3, int c4, int c5) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : same extended-register caveat, with a third spilled id in `$t2`
 *
 * See the note above.
 */
int vaAddSixFramesToContainer_Metropolis(int containerId, int c0, int c1, int c2, int c3,
                                         int c4, int c5)
{
    int ok0 = vaAddFrameToContainer_Metropolis(containerId, c0);
    int ok1 = vaAddFrameToContainer_Metropolis(containerId, c1);
    int ok2 = vaAddFrameToContainer_Metropolis(containerId, c2);
    int ok3 = vaAddFrameToContainer_Metropolis(containerId, c3);
    int ok4 = vaAddFrameToContainer_Metropolis(containerId, c4);
    int ok5 = vaAddFrameToContainer_Metropolis(containerId, c5);

    return ((((ok0 != 0 && ok1 != 0) && ok2 != 0) && ok3 != 0) && ok4 != 0) && ok5 != 0;
}

/* vaFontPrintCenterFunc  42 instructions
 * contract : (int x, void *unused, void *a, void *text, void *t0) -> int
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the fifth argument arrives in `$t0`; the second is accepted and never read
 *
 * ## IT PRINTS FIRST AND MEASURES SECOND
 *
 *     vaFontPrintFunc((float)x, 1.0f, a, text, t0, 1);
 *     width = vaGetTextWidthFunc(1.0f, text, t0);
 *     return x - (width >> 1);
 *
 * The print goes out at the *raw* x, and the centred coordinate is only computed afterwards
 * and handed back. So this does not centre its own output -- either the trailing `1` argument
 * puts `vaFontPrintFunc` into a centring mode of its own, or the caller is expected to use the
 * return for something else.
 *
 * ## The scale is the literal 1.0f in both calls
 *
 * `0x3f800000` materialised twice, so the source has two literals rather than a shared
 * variable -- the same pattern as the doubled `0.57f` in `playerTryHandleWeaponFireInput`.
 *
 * ## The halving is an arithmetic shift, so it rounds toward negative infinity
 *
 * `width >> 1` on a signed int. A negative width -- which `vaGetTextWidthFunc` should never
 * produce -- would centre off by one.
 */
int vaFontPrintCenterFunc_Metropolis(int x, void *unused, void *a, void *text, void *t0)
{
    int width;

    vaFontPrintFunc_Metropolis((float)x, 1.0f, a, text, t0, 1);
    width = vaGetTextWidthFunc_Metropolis(1.0f, text, t0);
    return x - (width >> 1);
}

/* vaPartType65UpdateOrbitSource  51 instructions
 * contract : (unsigned char *part) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A particle that orbits a *live* source position rather than a fixed point.
 *
 * ## THE ORBIT CENTRE IS A POINTER, DEREFERENCED EVERY FRAME
 *
 * `+0x20` holds a `float *`, and the x and z components are read through it on each update
 * (`source[0]` and `source[2]`). So the particle tracks a moving object -- and nothing here
 * validates the pointer, so the owner must outlive the particle.
 *
 * ## Only x and z are driven; y is integrated separately
 *
 * `+0x10` and `+0x18` take `source + radius * cos/sin`, while `+0xc` accumulates `+0x30`
 * independently. A horizontal orbit with a vertical drift.
 *
 * ## The death test compares an absolute angle delta against TWICE a threshold
 *
 * `angleAbsDelta(angle) < |threshold + threshold|` -- the doubling is written as an add of
 * the field to itself, and the `abs` is applied to the *sum*, not to the field. So a negative
 * threshold still yields a positive bound.
 *
 * The particle therefore dies when its angle comes back *near* its start, i.e. after
 * completing an orbit -- the delta shrinking is the terminating condition, not growing.
 *
 * ## A byte at `+0x8` is advanced by a signed byte at `+0x34`
 *
 * Wrapping arithmetic on a `char`, so this is a small cyclic counter -- likely a texture or
 * palette index -- stepping by a per-particle signed increment.
 */
void vaPartType65UpdateOrbitSource_Metropolis(unsigned char *part)
{
    const float *source;
    float angle;
    float c;
    float s;

    part[8] = (unsigned char)((char)part[8] + (char)part[0x34]);

    angle = angleAddWrapPi_Metropolis(*(float *)(part + 0x28));
    *(float *)(part + 0x28) = angle;
    *(float *)(part + 0x0C) += *(float *)(part + 0x30);

    source = *(const float **)(part + 0x20);
    c = vaFastCosf_Metropolis(*(float *)(part + 0x28));
    *(float *)(part + 0x10) = source[0] + *(float *)(part + 0x24) * c;

    s = vaFastSinf_Metropolis(*(float *)(part + 0x28));
    *(float *)(part + 0x18) = source[2] + *(float *)(part + 0x24) * s;

    {
        float delta = angleAbsDelta_Metropolis(*(float *)(part + 0x28));
        float bound = *(float *)(part + 0x2C) + *(float *)(part + 0x2C);

        if (bound < 0.0f) {
            bound = -bound;
        }
        if (delta < bound) {
            vaDeletePart_Metropolis(part);
        }
    }
}

/* vaPartType08SpawnMoveColorLerpFrame  56 instructions
 * contract : (float travel, const float *from, const float *to, unsigned int color,
 *             unsigned int endColor, int lifetime) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the lifetime arrives in `$t0`; Ghidra reports it as `in_t0` and drops it
 *
 * A spawner, not an updater -- the only function of its kind in the cluster so far.
 *
 * ## A ZERO LIFETIME DECLINES BEFORE ALLOCATING
 *
 * `if (t0 != 0 && (part = vaAllocPart(8)) != 0)`. The order matters: no allocation is
 * attempted for a zero-lifetime request, so the pool is not churned by degenerate calls.
 *
 * ## The rate is precomputed as `travel / lifetime`
 *
 * Stored at `+0x3c`, with the raw lifetime kept separately at `+0x38` and also written as a
 * short at `+0x0a`. Three copies of one number in three widths -- the short is what
 * `vaFastDecTimeShort` will tick, the int is the original, and the float is the per-frame
 * step. The divide happens once here rather than every frame in the updater, matching the
 * reciprocal-rate pattern in types 34 and 7d.
 *
 * ## The colour is written twice, to `+0x04` and `+0x30`
 *
 * Same value both times -- `+0x04` is the live colour the renderer reads and `+0x30` is the
 * lerp's start point, so the updater can interpolate from it toward `+0x34`.
 *
 * ## Two full quadword copies for the endpoints
 *
 * `from` into `+0x10` and `to` into `+0x20`, sixteen bytes each including the `w` lane.
 */
void vaPartType08SpawnMoveColorLerpFrame_Metropolis(float travel, const float *from,
                                                    const float *to, unsigned int color,
                                                    unsigned int endColor, int lifetime)
{
    unsigned char *part;

    if (lifetime == 0) {
        return;
    }
    part = (unsigned char *)vaAllocPart_Metropolis(8);
    if (part == 0) {
        return;
    }

    part[9] = 0xA4;
    part[3] = 0x48;
    *(long long *)(part + 0x10) = *(long long *)&from[0];
    *(long long *)(part + 0x18) = *(long long *)&from[2];
    *(unsigned int *)(part + 0x04) = color;
    part[1] = 0;
    *(int *)(part + 0x0C) = 0;
    part[8] = 0;
    part[2] = *g_partType08TexFrame;

    *(short *)(part + 0x0A) = (short)lifetime;
    *(long long *)(part + 0x20) = *(long long *)&to[0];
    *(long long *)(part + 0x28) = *(long long *)&to[2];
    *(unsigned int *)(part + 0x34) = endColor;
    *(float *)(part + 0x3C) = travel / (float)lifetime;
    *(unsigned int *)(part + 0x30) = color;
    *(int *)(part + 0x38) = lifetime;
}
