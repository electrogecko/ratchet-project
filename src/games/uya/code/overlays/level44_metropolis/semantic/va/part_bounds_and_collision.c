/* Bounds-culled particle updater and the collision-aware spawners (types 0d, 3c, 50, 7c)
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaAllocPart_Metropolis(int type);
extern void vaDeletePart_Metropolis(void *part);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern unsigned int vaColorLerpFunc_Metropolis(float t, unsigned int a, unsigned int b);
extern int randomIntMod_Metropolis(int modulus);
extern float randomFloatRange_Metropolis(float lo, float hi);
extern float randomSignedFloatRange_Metropolis(float magnitude);

extern unsigned char *g_partType0dTexFrame;   /* 0x29300c */
extern unsigned char *g_partType3cTexFrame;   /* 0x2930ac */
extern unsigned char *g_partType7cTexTable;   /* 0x2931c8 */

#define PART_FLAGS1   0x01
#define PART_TEXFRAME 0x02
#define PART_BLEND    0x03
#define PART_COLOR    0x04
#define PART_SEED     0x08
#define PART_RENDER   0x09
#define PART_LIFETIME 0x0A
#define PART_HEIGHT   0x0C

#define WORLD_SCALE 210000.0f

/* vaPartType50UpdateBoundsDampedColor  87 instructions
 * contract : (unsigned char *part) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## SIX BOUNDS TESTS AND THE TIMER SHARE ONE `||` CHAIN
 *
 * `x < 2 || x > 1021 || y < 2 || y > 1021 || z < 2 || z > 1021 || expired` -- all seven
 * conditions lead to the same delete. The window `[2, 1021]` is symmetric about 1024 minus
 * three, which is the world scale `vaWorldSpaceToScreenSpace` uses; so this is a
 * "still inside the unit cube" test with a three-unit margin, not an arbitrary clamp.
 *
 * ## THE TWO DAMPING PATHS DIFFER IN BOTH FACTOR AND TARGET COLOUR
 *
 * `+0x20 == 0` gives `height *= 0.95` toward `0x603f1008`; otherwise `*= 0.99` toward
 * `0x30ffffff`. So one mode shrinks fast toward a dark tint and the other slowly toward
 * white. Both then lerp the *live* colour toward that target.
 *
 * ## THE LERP FACTOR IS `(lifetime - 1) / lifetime`, RECOMPUTED EVERY FRAME
 *
 * An integer divide converted to float, so it approaches 1 as the particle ages -- meaning
 * the colour moves *less* each frame, not more. Early frames shift hardest.
 *
 * Note the timer has already been decremented by the `||` chain before this reads it, so the
 * value used is the post-decrement one.
 *
 * ## Both arms load the same two fields before diverging
 *
 * `sVar1 = lifetime` and `fVar6 = height` are read identically in each branch rather than
 * once above the `if`. Two pairs of loads, one outcome.
 */
void vaPartType50UpdateBoundsDampedColor_Metropolis(unsigned char *part)
{
    short lifetime;
    float height;
    float damping;
    unsigned int target;

    if (*(float *)(part + 0x10) < 2.0f || *(float *)(part + 0x10) > 1021.0f
        || *(float *)(part + 0x14) < 2.0f || *(float *)(part + 0x14) > 1021.0f
        || *(float *)(part + 0x18) < 2.0f || *(float *)(part + 0x18) > 1021.0f
        || vaFastDecTimeShort_Metropolis((short *)(part + PART_LIFETIME)) != 0) {
        vaDeletePart_Metropolis(part);
        return;
    }

    if (*(int *)(part + 0x20) == 0) {
        lifetime = *(short *)(part + PART_LIFETIME);
        height = *(float *)(part + PART_HEIGHT);
        target = 0x603F1008;
        damping = 0.95f;
    } else {
        lifetime = *(short *)(part + PART_LIFETIME);
        height = *(float *)(part + PART_HEIGHT);
        damping = 0.99f;
        target = 0x30FFFFFF;
    }

    *(float *)(part + PART_HEIGHT) = height * damping;
    *(unsigned int *)(part + PART_COLOR) = vaColorLerpFunc_Metropolis(
        (float)(lifetime - 1) / (float)(int)lifetime, target,
        *(unsigned int *)(part + PART_COLOR));
}

/* vaPartType0dSpawnTwoPhaseAlphaScale  89 instructions
 * contract : (const float *position, int spinStep, unsigned int color,
 *             float rateLo, float scale, float height) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `randomFloatRange`'s upper bound is in `$f13`'s pair and is unattributed; the
 *            `$f15`/`$f16` parameters are recovered from their stores
 *
 * The spawner for the two-phase envelope updater in `part_spawners.c`.
 *
 * ## ALL THREE POSITION COMPONENTS ARE JITTERED INDEPENDENTLY
 *
 * `randomSignedFloatRange(0.0)` three times, each added to one component *after* the quad has
 * been copied in. The argument is a literal zero, so the magnitude must come from the
 * function's own state -- it is the only randomiser in the cluster called with a constant.
 *
 * ## THE SPIN DIRECTION IS A COIN FLIP ON THE STEP'S SIGN
 *
 * `randomIntMod(2)` picks `+spinStep` or `-spinStep` into `+0x28` -- the byte the updater adds
 * to its seed counter each frame. So half the particles rotate each way.
 *
 * ## The lifetime is a hard-coded 10, matching the updater's rise phase
 *
 * The updater computes `(10 - lifetime) * 9.6` for its ramp, so the constant appears in both
 * halves and they must stay in step.
 *
 * ## The base colour is masked to 24 bits into `+0x34`
 *
 * `color & 0xffffff` -- the alpha is stripped, because the updater supplies it from the
 * envelope. The full colour also goes to `+0x04` as the initial value.
 */
void vaPartType0dSpawnTwoPhaseAlphaScale_Metropolis(const float *position, int spinStep,
                                                    unsigned int color, float rateLo,
                                                    float scale, float height)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0xD);
    float jitter;

    if (part == 0) {
        return;
    }

    part[PART_BLEND] = 0x48;
    *(float *)(part + PART_HEIGHT) = height;
    part[PART_RENDER] = 0x44;
    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(unsigned int *)(part + PART_COLOR) = color;
    part[PART_FLAGS1] = 0;
    part[PART_SEED] = 0;
    part[PART_TEXFRAME] = *g_partType0dTexFrame;

    jitter = randomSignedFloatRange_Metropolis(0.0f);
    *(float *)(part + 0x10) += jitter;
    jitter = randomSignedFloatRange_Metropolis(0.0f);
    *(float *)(part + 0x14) += jitter;
    jitter = randomSignedFloatRange_Metropolis(0.0f);
    *(short *)(part + PART_LIFETIME) = 10;
    *(float *)(part + 0x18) += jitter;

    *(int *)(part + 0x24) = 0;
    if (randomIntMod_Metropolis(2) == 0) {
        *(int *)(part + 0x28) = -spinStep;
    } else {
        *(int *)(part + 0x28) = spinStep;
    }
    *(unsigned int *)(part + 0x34) = color & 0xFFFFFF;

    jitter = randomFloatRange_Metropolis(rateLo, 0.0f);
    *(float *)(part + 0x30) = scale;
    *(float *)(part + 0x2C) = jitter;
}

/* vaPartType7cSpawnCollisionSphereFade  83 instructions
 * contract : (unsigned int a, const float *position, const float *velocity,
 *             unsigned int color, int lifetime, unsigned char b, unsigned char c,
 *             unsigned int texIndex, float d, float e, float f) -> int
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : eleven parameters spread across `$4`-`$11` and `$f12`-`$f14`; the pairing of
 *            each register to its field is exact, the declaration order is the ABI's
 *
 * ## THE TEXTURE IS SELECTED FROM A TABLE BY A CALLER-SUPPLIED BYTE
 *
 * `g_partType7cTexTable[texIndex & 0xff]` -- the only spawner in the cluster whose frame is
 * chosen by the caller rather than read from a fixed pointer or a mode.
 *
 * ## The reciprocal lifetime is stored where other types keep a position component
 *
 * `+0x1c = 1.0 / lifetime`, which is the `w` lane of the position quad written just before
 * it. So the fourth component of that vector is repurposed as the fade rate, and the quad
 * copy's `w` is dead.
 *
 * ## The alpha byte is extracted from the colour into its own field
 *
 * `+0x3c = (char)(color >> 24)` alongside the full colour at `+0x04`. Two copies again, as in
 * type 0d -- the updater needs the original alpha after the live one has been modified.
 *
 * ## `$f13` is stored twice, to `+0x0c` and `+0x34`
 *
 * One incoming float feeding two fields, with `$f12` and `$f14` each feeding one.
 */
int vaPartType7cSpawnCollisionSphereFade_Metropolis(unsigned int a, const float *position,
                                                    const float *velocity,
                                                    unsigned int color, int lifetime,
                                                    unsigned char b, unsigned char c,
                                                    unsigned int texIndex, float d,
                                                    float e, float f)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x7C);

    if (part == 0) {
        return 0;
    }

    part[PART_FLAGS1] = 0;
    part[PART_BLEND] = 0x48;
    part[PART_RENDER] = 0x44;
    part[PART_SEED] = (unsigned char)randomIntMod_Metropolis(0x100);
    *(float *)(part + PART_HEIGHT) = e;
    part[PART_TEXFRAME] = g_partType7cTexTable[texIndex & 0xFF];
    *(unsigned int *)(part + PART_COLOR) = color;
    *(short *)(part + PART_LIFETIME) = (short)lifetime;

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(float *)(part + 0x1C) = 1.0f / (float)lifetime;

    *(unsigned int *)(part + 0x30) = a;
    *(long long *)(part + 0x20) = *(long long *)&velocity[0];
    *(long long *)(part + 0x28) = *(long long *)&velocity[2];
    part[0x3D] = c;
    *(float *)(part + 0x2C) = d;
    *(float *)(part + 0x34) = e;
    *(float *)(part + 0x38) = f;
    part[0x3C] = (unsigned char)(color >> 24);
    part[0x3E] = b;

    return (int)part;
}

/* vaPartType3cSpawnCollisionColorFade  87 instructions
 * contract : (const float *position, const float *target, unsigned int color,
 *             short lifetime, unsigned char seed, int relative, int renderSel,
 *             void *anchor, float height) -> void *
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : nine parameters recovered from register use; the `$t1 == 1` branch's stack
 *            handling is reconstructed from the stores, not from Ghidra's rendering
 *
 * ## MODE 1 CONVERTS THE TARGET INTO A RELATIVE OFFSET AT SPAWN TIME
 *
 * When `relative == 1` the anchor's position (`anchor + 0x10`) is subtracted from the
 * particle's own, and the difference is stored at `+0x30`..`+0x38`. A **null anchor
 * substitutes the zero vector** rather than declining -- so mode 1 with no anchor stores the
 * absolute position, silently.
 *
 * The stack scratch is zeroed first and only overwritten when the anchor exists, which is what
 * makes the null case fall through to a subtraction of zero.
 *
 * ## The render byte is computed, not assigned
 *
 * `part[0x09] = ((renderSel >> 5) << 4) + 1` -- so bits 5 and up of a caller value become
 * bits 4 and up of the render byte, with bit 0 forced on. Every other spawner writes a
 * literal there.
 *
 * ## The target quad is copied as three separate words
 *
 * `+0x20`, `+0x24`, `+0x28` from `anchor[0]`, `[1]`, `[2]` -- three `lw`/`sw` pairs rather
 * than the `lq`/`sq` every other spawner uses for a vector. The `w` lane is deliberately not
 * copied, because `+0x2c` holds the anchor pointer instead.
 */
void *vaPartType3cSpawnCollisionColorFade_Metropolis(const float *position,
                                                     const unsigned int *target,
                                                     unsigned int color, short lifetime,
                                                     unsigned char seed, int relative,
                                                     int renderSel, void *anchor,
                                                     float height)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x3C);
    float origin[4];

    if (part == 0) {
        return part;
    }

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];

    *(unsigned int *)(part + 0x20) = target[0];
    *(unsigned int *)(part + 0x24) = target[1];
    *(unsigned int *)(part + 0x2C) = (unsigned int)anchor;
    *(unsigned int *)(part + 0x28) = target[2];
    *(int *)(part + 0x3C) = relative;

    if (relative == 1) {
        origin[0] = 0.0f;
        origin[1] = 0.0f;
        origin[2] = 0.0f;
        origin[3] = 0.0f;
        if (*(void **)(part + 0x2C) != 0) {
            unsigned char *a = *(unsigned char **)(part + 0x2C);

            origin[0] = *(float *)(a + 0x10);
            origin[1] = *(float *)(a + 0x14);
            origin[2] = *(float *)(a + 0x18);
            origin[3] = *(float *)(a + 0x1C);
        }
        *(float *)(part + 0x30) = *(float *)(part + 0x10) - origin[0];
        *(float *)(part + 0x34) = *(float *)(part + 0x14) - origin[1];
        *(float *)(part + 0x38) = *(float *)(part + 0x18) - origin[2];
    }

    *(unsigned int *)(part + PART_COLOR) = color;
    part[PART_RENDER] = (unsigned char)(((renderSel >> 5) << 4) + 1);
    part[PART_BLEND] = 0x48;
    *(float *)(part + PART_HEIGHT) = height * WORLD_SCALE;
    part[PART_SEED] = seed;
    part[PART_FLAGS1] = 0;
    *(short *)(part + PART_LIFETIME) = lifetime;
    part[PART_TEXFRAME] = *g_partType3cTexFrame;

    return part;
}
