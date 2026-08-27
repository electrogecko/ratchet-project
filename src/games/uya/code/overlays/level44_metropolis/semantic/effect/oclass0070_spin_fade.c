/* OClass 0070 spinning grow/fade particle creation and update
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);          /* 0x46a400 */
extern void vaMobyDeleteFunc_Metropolis(void *moby);                          /* 0x46a7b0 */
extern float randomFloatRange_Metropolis(float lo, float hi);                 /* 0x474788 */
extern void mobySetColorRgb_Metropolis(void *moby, int r, int g, int b);      /* 0x46c8c0 */
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);         /* 0x46d628 */
extern float angleAddWrapPi_Metropolis(float angle, float delta);             /* 0x452f08 */
extern int vaFastDecTimeShort_Metropolis(short *timer);                       /* 0x451ba8 */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

#define MOBY_STATE       0x0020
#define MOBY_OPACITY     0x0023
#define MOBY_SCALE       0x002C
#define MOBY_UPDATE_DIST 0x0030
#define MOBY_DRAWN       0x0031
#define MOBY_DRAW_DIST   0x0032
#define MOBY_PVAR        0x0068
#define MOBY_ROTATION    0x00F0
#define MOBY_POSITION    0x0010

#define PV_VECTOR           0x0000
#define PV_SOURCE           0x0010
#define PV_LIFETIME         0x0014
#define PV_FULL_SCALE       0x0018
#define PV_TIMER            0x001C  /* short */
#define PV_ORIGINAL_OPACITY 0x001E  /* short */

/* effectOClass0070Create  448 bytes / 112 instructions
 * contract : (void *source, const Vec4 *position, const Vec4 *vector, int lifetime,
 *             unsigned char red, unsigned char green, unsigned char blue,
 *             unsigned char opacity, float scale) -> Moby *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * hand_reason: NO -- hand-written assembly (MMI `por`)
 * risks    : pvar vector/source meanings are not consumed by this pair; float/integer source
 *            ordering is ABI-ambiguous, and the declaration follows register-proven roles
 *
 * ## NINE ARGUMENTS, NOT GHIDRA'S FIVE
 *
 * Integer-class arguments fill `$4..$11`: source, position, vector, lifetime, RGB and opacity.
 * Scale travels independently in `$f12`. Ghidra drops `$8..$11`, so its rendering loses all
 * four color/opacity inputs. Retail masks each of those registers to one byte before use.
 *
 * ## `por` MAKES THE CREATOR HAND-WRITTEN
 *
 * `beqz created,epilogue` has `por $2,$0,$0` in its delay slot. The zero quad becomes a stack
 * rotation seed when creation succeeds; three `randomFloatRange(-pi,pi)` calls replace XYZ and W
 * stays zero. GCC will not emit the MMI zeroing instruction for ordinary C initialization.
 *
 * ## THE FUNCTION RETURNS THE MOBY EVEN THOUGH GHIDRA TYPES IT VOID
 *
 * `$2` is set from the new moby in the allocation branch delay slot and set from the saved moby
 * again at the common epilogue. Existing callers mostly ignore it, but the duplicated return
 * maintenance is deliberate. This is the sixth dropped-return instance.
 *
 * ## LIFETIME STARTS FOUR TICKS IN, AND THE FIRST SIZE IS `4 / lifetime`
 *
 * The full 32-bit lifetime is stored at pvar `+0x14`. The initial short timer is formed from an
 * **unsigned halfword reload** of that field minus four, then sign-extended in the scale formula:
 * `(lifetime - timer) * fullScale / lifetime`. Normal positive inputs therefore begin at four
 * ticks of growth. Do not simplify the timer to `lifetime - 4` without preserving the 16-bit
 * truncation.
 *
 * Original opacity is stored as a short in the transform-refresh call's delay slot, after the
 * same low byte has been written to moby `+0x23`.
 */
void *effectOClass0070Create_Metropolis(void *source, const Vec4 *position,
                                        const Vec4 *vector, int lifetime,
                                        unsigned char red, unsigned char green,
                                        unsigned char blue, unsigned char opacity,
                                        float scale)
{
    unsigned char *moby;
    unsigned char *pvars;
    Vec4 randomRotation = {0.0f, 0.0f, 0.0f, 0.0f}; /* retail MMI `por` seed */
    short timer;
    float fullScale;

    moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x0070, 0x80);
    if (moby == 0) {
        return 0;
    }

    randomRotation.x = randomFloatRange_Metropolis(-3.1415927f, 3.1415927f);
    randomRotation.y = randomFloatRange_Metropolis(-3.1415927f, 3.1415927f);
    randomRotation.z = randomFloatRange_Metropolis(-3.1415927f, 3.1415927f);

    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    moby[MOBY_STATE] = 0;
    moby[MOBY_OPACITY] = opacity;
    moby[MOBY_UPDATE_DIST] = 0xFF;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x01FF;
    moby[MOBY_DRAWN] = 1;
    mobySetColorRgb_Metropolis(moby, red, green, blue);

    fullScale = *(float *)(moby + MOBY_SCALE) * scale;
    *(float *)(pvars + PV_FULL_SCALE) = fullScale;
    *(float *)(moby + MOBY_SCALE) = 0.0f;
    *(void **)(pvars + PV_SOURCE) = source;
    *(Vec4 *)(moby + MOBY_POSITION) = *position;
    *(Vec4 *)(pvars + PV_VECTOR) = *vector;
    *(Vec4 *)(moby + MOBY_ROTATION) = randomRotation;
    *(int *)(pvars + PV_LIFETIME) = lifetime;

    timer = (short)((unsigned short)lifetime - 4);
    *(short *)(pvars + PV_TIMER) = timer;
    *(float *)(moby + MOBY_SCALE) =
        ((float)(lifetime - (int)timer) * fullScale) / (float)lifetime;
    *(short *)(pvars + PV_ORIGINAL_OPACITY) = (short)opacity; /* jal delay-slot store */
    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    return moby;
}

/* effectOClass0070Update  244 bytes / 61 instructions
 * contract : (Moby *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## SCALE IS COMPUTED BEFORE THE TIMER DECREMENTS
 *
 * Update first repeats `(lifetime-timer)*fullScale/lifetime`, then spins, then calls the short
 * decrement helper. Because create already used the same initial timer, the `4/lifetime` size is
 * visible for creation and the first update. Reordering decrement before scale removes that
 * repeated frame.
 *
 * ## THREE TWO-FLOAT ANGLE CALLS ARE PIPELINED THROUGH DELAY SLOTS
 *
 * Each rotation component receives `angleAddWrapPi(component, 0x3d567751)` -- approximately
 * pi/60 or three degrees. Ghidra drops the `$f13` increment from all three calls. X is stored in
 * the Y call's delay slot, Y in the Z call's, and Z immediately afterward.
 *
 * ## THE FAST-DECREMENT RETURN IS AN EXPIRY PREDICATE
 *
 * `vaFastDecTimeShort` returns zero only while the decremented timer remains positive. Any
 * nonzero result deletes the moby. While positive, opacity fades only when
 * `timer < trunc(lifetime/2)`, using `timer * originalOpacity / half`. The comparison is strict,
 * so exact half-life retains full opacity for that frame.
 */
void effectOClass0070Update_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    int lifetime = *(int *)(pvars + PV_LIFETIME);
    short timer = *(short *)(pvars + PV_TIMER);
    float fullScale = *(float *)(pvars + PV_FULL_SCALE);
    int halfLifetime;

    *(float *)(moby + MOBY_SCALE) =
        ((float)(lifetime - (int)timer) * fullScale) / (float)lifetime;

    *(float *)(moby + MOBY_ROTATION + 0) = angleAddWrapPi_Metropolis(
        *(float *)(moby + MOBY_ROTATION + 0), 0.05235988f); /* 0x3d567751 */
    *(float *)(moby + MOBY_ROTATION + 4) = angleAddWrapPi_Metropolis(
        *(float *)(moby + MOBY_ROTATION + 4), 0.05235988f);
    *(float *)(moby + MOBY_ROTATION + 8) = angleAddWrapPi_Metropolis(
        *(float *)(moby + MOBY_ROTATION + 8), 0.05235988f);

    if (vaFastDecTimeShort_Metropolis((short *)(pvars + PV_TIMER)) != 0) {
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }

    timer = *(short *)(pvars + PV_TIMER);
    halfLifetime = lifetime / 2; /* retail signed truncation toward zero */
    if ((int)timer < halfLifetime) {
        moby[MOBY_OPACITY] = (unsigned char)(
            ((int)timer * (int)*(short *)(pvars + PV_ORIGINAL_OPACITY)) / halfLifetime);
    }
}
