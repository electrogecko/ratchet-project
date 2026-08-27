/* Moby angle springs, visual clones and impact effects (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float angleSubWrapPi_Metropolis(float a, float b);
extern float angleAddWrapPi_Metropolis(float a, float b);

/* 0x3E20D97C is pi/20 -- about 9 degrees. The angular error is divided by it and
 * clamped to +/-1, so the spring force saturates once the error exceeds 9 degrees
 * and the response is linear only inside that band. */
#define SPRING_ERROR_SCALE 0.15707963f

/* mobyAngleSpringDamper  49 instructions
 * contract : (float *velocity, float current, float target, float gain,
 *             float damping, float limit) -> float, the new angle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A critically-damped-ish angular spring, wrapped to +/-pi at both ends.
 *
 * ## Three clamps, and the third is what makes it stable
 *
 *   1. the normalised error is clamped to +/-1, saturating the spring beyond ~9deg
 *   2. the velocity is clamped to +/-limit, but ONLY when limit is non-zero -- a
 *      zero limit means "unlimited", not "frozen"
 *   3. the velocity is clamped to +/- the absolute error
 *
 * The third is the important one: it guarantees `|velocity| <= |error|`, so the
 * step can never carry the angle past its target. Overshoot is impossible by
 * construction rather than by tuning, which is why there is no separate settle
 * test anywhere.
 *
 * Dropping clamp 3 would leave a spring that still looks correct in isolation and
 * oscillates at high gain.
 */
float mobyAngleSpringDamper_Metropolis(float *velocity, float current, float target,
                                       float gain, float damping, float limit)
{
    float error = angleSubWrapPi_Metropolis(target, current);
    float norm = error / SPRING_ERROR_SCALE;
    float v;

    if (norm > 1.0f) {
        norm = 1.0f;
    } else if (norm < -1.0f) {
        norm = -1.0f;
    }

    v = *velocity;
    v = v + (gain * norm - damping * v);
    *velocity = v;

    if (limit != 0.0f) {
        if (limit < v) {
            *velocity = limit;
        } else if (v < -limit) {
            *velocity = -limit;
        }
    }

    {
        float mag = (error < 0.0f) ? -error : error;

        if (mag < *velocity) {
            *velocity = mag;
        } else if (*velocity < -mag) {
            *velocity = -mag;
        }
    }

    return angleAddWrapPi_Metropolis(current, *velocity);
}

/* The angle lives at Moby +0xf8, which is rotation[2] -- the yaw. */
#define MOBY_YAW 0xF8

/* mobyAngleSpringDamperWithState  53 instructions
 * contract : (Moby *m, float *velocity, float target, float gain, float damping,
 *             float limit) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the same body as mobyAngleSpringDamper with the angle read from and
 *            written back to the moby's yaw instead of passed and returned. Retail
 *            duplicates the whole thing rather than wrapping the other, which is
 *            why both appear at full length.
 * note     : +0xf8 is rotation[2] in horizon's layout, so an "angle spring" on a
 *            moby means specifically its yaw. Neither pitch nor roll has an
 *            equivalent here.
 */
void mobyAngleSpringDamperWithState_Metropolis(Moby *m, float *velocity, float target,
                                               float gain, float damping, float limit)
{
    unsigned char *p = (unsigned char *)m;

    *(float *)(p + MOBY_YAW) = mobyAngleSpringDamper_Metropolis(
        velocity, *(float *)(p + MOBY_YAW), target, gain, damping, limit);
}

extern void *vaMobyCreateFunc_Metropolis(int oClass, int flags);

/* Clone record layout, four parallel arrays indexed by the live count at +0x148:
 *   +0x100  the caller's tag        +0x110  the slot index
 *   +0x120  the spawned moby        +0x130  a float parameter
 * The source moby is at +0x144 and the cap is four entries. */
#define CLONE_TAGS   0x100
#define CLONE_SLOTS_ 0x110
#define CLONE_MOBIES 0x120
#define CLONE_PARAMS 0x130
#define CLONE_SOURCE 0x144
#define CLONE_COUNT_ 0x148
#define CLONE_MAX    4

/* mobyVisualCloneSpawnSlot  69 instructions
 * contract : (void *record, int tag, int slot, float param) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Spawns a visual duplicate of the record's source moby and files it in four
 * parallel arrays. Silently does nothing when four clones already exist, when the
 * slot is 9 or above, or when the moby allocation fails.
 *
 * ## What a "visual" clone copies
 *
 * Only appearance: the halfwords at +0x7c and +0x32, the lighting doubleword at
 * +0x38, scale at +0x2c, and the word at +0x78. No position, no state, no update
 * pointer. That is what makes it visual rather than a real duplicate.
 *
 * The +0x38 copy is a single `ld`/`sd` moving `lights` and `primaryColor` together
 * -- the **fourth** independent appearance of that field pairing.
 *
 * ## modeBits is written twice, and the second write wins
 *
 * It stores 0x80a, then immediately stores `(source->modeBits & 0x8000) | 0x80a`.
 * The first store is dead. Preserved because removing it is the kind of tidy-up
 * that silently changes instruction counts in a later matching attempt, and
 * because the pair shows the constant was written before the inherited bit was
 * considered.
 *
 * The clone's opacity at +0x23 takes the caller's tag directly, so `tag` is an
 * opacity in the source's terms.
 */
void mobyVisualCloneSpawnSlot_Metropolis(void *record, int tag, int slot, float param)
{
    unsigned char *r = (unsigned char *)record;
    Moby *src;
    Moby *clone;
    int n;

    if (*(int *)(r + CLONE_COUNT_) == CLONE_MAX || slot >= 9) {
        return;
    }

    src = *(Moby **)(r + CLONE_SOURCE);
    clone = (Moby *)vaMobyCreateFunc_Metropolis(src->oClass, 0x80);
    if (clone == 0) {
        return;
    }

    {
        unsigned char *c = (unsigned char *)clone;
        unsigned char *s = (unsigned char *)src;

        *(unsigned short *)(c + 0x7C) = *(unsigned short *)(s + 0x7C);
        *(unsigned short *)(c + 0x32) = *(unsigned short *)(s + 0x32);
        clone->lights = src->lights;
        clone->primaryColor = src->primaryColor;
        clone->scale = src->scale;
        *(unsigned int *)(c + 0x78) = *(unsigned int *)(s + 0x78);

        clone->modeBits = 0x80A;                       /* dead store, see note */
        c[0x31] = 1;
        c[0x30] = 0;
        *(int *)(c + 0x98) = 0;
        c[0x23] = (unsigned char)tag;
        clone->modeBits = (unsigned short)((src->modeBits & 0x8000) | 0x80A);
    }

    n = *(int *)(r + CLONE_COUNT_);
    *(int *)(r + CLONE_SLOTS_ + n * 4) = slot;
    *(int *)(r + CLONE_TAGS + n * 4) = tag;
    *(float *)(r + CLONE_PARAMS + n * 4) = param;
    *(Moby **)(r + CLONE_MOBIES + n * 4) = clone;
    *(int *)(r + CLONE_COUNT_) = n + 1;
}

extern void *mobyGetPVarStateObject_Metropolis(Moby *m);
extern void effectEmitImpactBurst_Metropolis(Moby *m, void *a1, void *a2,
                                             int a3, void *t0, void *t1,
                                             void *t2, void *t3,
                                             float f12, float f13, float f14,
                                             float f15, float f16, float f17,
                                             float f18, int stack0, int stack8);

/* mobySpawnImpactEffectUnlessStateObjectActive  63 instructions
 * contract : (Moby *m, ... 15 forwarded arguments ...) -> void
 * confidence: high on the gate; the forwarded arguments are untyped
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : this function's only job is a guard -- everything else is argument
 *            shuffling into a 17-argument call, with eight integers in registers,
 *            seven floats in $f12..$f18 and two more words on the stack. The
 *            forwarded values are moved through saved registers untouched, so
 *            nothing here says what any of them are.
 *
 * Suppresses the impact burst when the moby's pVar state object reports state 2 at
 * +0x0e -- the same byte `attachedMobyTargetIsEligible` tests against 3. So +0x0e
 * is a small state enum with at least two meaningful values, both of which suppress
 * something.
 *
 * A missing state object does NOT suppress: the null path falls through to the
 * emit. Only an object actively reporting 2 blocks it.
 */
void mobySpawnImpactEffectUnlessStateObjectActive_Metropolis(
        Moby *m, void *a1, void *a2, int a3, void *t0, void *t1, void *t2, void *t3,
        float f12, float f13, float f14, float f15, float f16, float f17, float f18)
{
    unsigned char *state = (unsigned char *)mobyGetPVarStateObject_Metropolis(m);

    if (state != 0 && state[0x0E] == 2) {
        return;
    }

    effectEmitImpactBurst_Metropolis(m, a1, a2, a3, t0, t1, t2, t3,
                                     f13, f14, f15, f16, f17, f18, f12, 0, 3);
}
