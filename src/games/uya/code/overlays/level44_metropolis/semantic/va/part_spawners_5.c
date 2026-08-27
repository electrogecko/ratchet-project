/* Particle spawners for types 17, 22, 35 and 61 (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern void *vaAllocPart_Metropolis(int type);
extern int randomIntMod_Metropolis(int modulus);
extern int randomIntRangeInclusive_Metropolis(int lo, int hi);
extern float randomFloatRange_Metropolis(float lo, float hi);
extern float randomSignedFloatRange_Metropolis(float lo, float hi);
extern float randomAngleRadians_Metropolis(void);
extern float mobyProjectGroundAlignedVector_Metropolis(const float *position, void *ctx);
extern void vaPartType61UpdateAlphaMoveWorldOffset_Metropolis(void *part);

extern unsigned char *g_partType17TexFrame;   /* 0x293034 */
extern unsigned char *g_partType22TexFrame;   /* 0x293060 */
extern unsigned char *g_partType35TexFrame;   /* 0x2930ac -- shared with type 3c */
extern unsigned char *g_partType61TexTable;   /* 0x29315c */

#define PART_FLAGS1   0x01
#define PART_TEXFRAME 0x02
#define PART_BLEND    0x03
#define PART_COLOR    0x04
#define PART_SEED     0x08
#define PART_RENDER   0x09
#define PART_LIFETIME 0x0A
#define PART_HEIGHT   0x0C

#define WORLD_SCALE 210000.0f

/* vaPartType22SpawnColorGlyphLifetime  96 instructions
 * contract : (const float *position, const float *velocity, int color,
 *             float scale, float groundY) -> void *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : three `randomFloatRange` upper bounds are unattributed
 *
 * ## `-1.0` MEANS "PROJECT ONTO THE GROUND FOR ME"
 *
 * `if (groundY == -1.0) groundY = mobyProjectGroundAlignedVector(position, 0);` -- a fifth
 * sentinel convention in the particle system, and the only one that triggers a *collision
 * query* rather than a random draw. An exact float comparison, so a value that merely rounds
 * to -1 does not qualify.
 *
 * ## THE SEED IS BIASED TO THE BOTTOM OF ITS RANGE
 *
 * `(char)randomIntRangeInclusive(-10, 10) + -0x80` -- so the byte lands in `0x76`..`0x8a`
 * as unsigned, i.e. clustered tightly around 0x80 rather than spread over the full range like
 * every other spawner's `randomIntMod(0xff)`.
 *
 * ## The lifetime is drawn from 70 to 140 frames
 *
 * `randomIntRangeInclusive(0x46, 0x8c)` -- the widest lifetime range in the cluster, and one
 * of only two spawners that randomise it at all (type 2a is the other).
 *
 * ## Two rates with reciprocal-looking constants
 *
 * `randomFloatRange(0.029088823, ...)` and `randomFloatRange(0.008333334, ...)`. The second
 * is `1/120`; the first is close to `1/34.4` but not exactly a round reciprocal.
 *
 * ## The velocity is copied component-wise, not as a quad
 *
 * Three `lw`/`sw` pairs where the position uses `lq`/`sq`. The `w` lane of the velocity is
 * deliberately not copied.
 */
void *vaPartType22SpawnColorGlyphLifetime_Metropolis(const float *position,
                                                     const float *velocity, int color,
                                                     float scale, float groundY)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x22);
    float draw;

    if (part == 0) {
        return part;
    }

    *(int *)(part + PART_COLOR) = color;
    part[PART_FLAGS1] = 0;
    part[PART_BLEND] = 0x44;
    part[PART_RENDER] = 0x44;

    draw = randomFloatRange_Metropolis(0.75f, 0.0f);
    *(float *)(part + 0x2C) = draw * scale;
    *(unsigned int *)(part + PART_HEIGHT) = 0x45A41000;   /* 5250.0f */

    part[PART_SEED] =
        (unsigned char)((char)randomIntRangeInclusive_Metropolis(-10, 10) - 0x80);
    part[PART_TEXFRAME] = *g_partType22TexFrame;
    *(short *)(part + PART_LIFETIME) =
        (short)randomIntRangeInclusive_Metropolis(0x46, 0x8C);

    if (groundY == -1.0f) {
        *(float *)(part + 0x30) =
            mobyProjectGroundAlignedVector_Metropolis(position, 0);
    } else {
        *(float *)(part + 0x30) = groundY;
    }

    *(float *)(part + 0x34) = randomAngleRadians_Metropolis();
    *(float *)(part + 0x38) = randomFloatRange_Metropolis(0.029088823f, 0.0f);
    *(float *)(part + 0x3C) = randomFloatRange_Metropolis(0.008333334f, 0.0f);

    *(float *)(part + 0x20) = velocity[0];
    *(float *)(part + 0x24) = velocity[1];
    *(float *)(part + 0x28) = velocity[2];
    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];

    return part;
}

/* vaPartType17SpawnStagedAlphaVelocity  99 instructions
 * contract : (const float *position, short spin, const float *stage, unsigned int color,
 *             int scaleInt, float jitterMagnitude, float rateLo, float rateHi,
 *             float height) -> void *partOrNull
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE COLOUR IS OR-ED WITH `0x20000000` FOR THE LIVE FIELD ONLY
 *
 *     part[0x04] = color | 0x20000000;
 *     part[0x20] = color;
 *
 * So the rendered colour carries a bit the stored original does not. Bit 29 sits in the alpha
 * byte's low bits, so this forces a minimum alpha of 0x20 that the updater can fade away
 * from -- and `+0x20` keeps the caller's value for reference.
 *
 * ## The same three-axis jitter as type 0d, and the same coin-flipped spin
 *
 * Three `randomSignedFloatRange(0.0,jitterMagnitude)` calls are added to the position, and
 * `randomIntMod(2)` choosing the sign of `spin` into `+0x28`. Type 0d does both identically
 * -- but stores its spin as an *int* at `+0x28` where this one stores a *short*.
 *
 * ## A four-float stage vector is copied to `+0x30`, overlapping nothing
 *
 * Sixteen bytes at `+0x30`..`+0x3f`, and then `+0x3c` is immediately overwritten with
 * `0x41f00000` (30.0f). So the fourth component of the copy is dead.
 *
 * ## The lifetime is a hard-coded 10, as in type 0d
 */
void *vaPartType17SpawnStagedAlphaVelocity_Metropolis(
    const float *position, short spin, const float *stage,
    unsigned int color, int scaleInt, float jitterMagnitude,
    float rateLo, float rateHi, float height)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x17);
    float jitter;

    if (part == 0) {
        return 0;
    }

    part[PART_RENDER] = 0x74;
    part[PART_BLEND] = 0x48;
    *(float *)(part + PART_HEIGHT) = height;
    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(unsigned int *)(part + PART_COLOR) = color | 0x20000000;
    part[PART_FLAGS1] = 0;
    part[PART_SEED] = 0;
    part[PART_TEXFRAME] = *g_partType17TexFrame;

    jitter = randomSignedFloatRange_Metropolis(0.0f, jitterMagnitude);
    *(float *)(part + 0x10) += jitter;
    jitter = randomSignedFloatRange_Metropolis(0.0f, jitterMagnitude);
    *(float *)(part + 0x14) += jitter;
    jitter = randomSignedFloatRange_Metropolis(0.0f, jitterMagnitude);
    *(short *)(part + PART_LIFETIME) = 10;
    *(float *)(part + 0x1C) = (float)scaleInt;
    *(float *)(part + 0x18) += jitter;

    *(int *)(part + 0x24) = 0;
    *(unsigned int *)(part + 0x20) = color;

    if (randomIntMod_Metropolis(2) == 0) {
        *(short *)(part + 0x28) = -spin;
    } else {
        *(short *)(part + 0x28) = spin;
    }
    *(float *)(part + 0x2C) = randomFloatRange_Metropolis(rateLo, rateHi);

    *(long long *)(part + 0x30) = *(long long *)&stage[0];
    *(long long *)(part + 0x38) = *(long long *)&stage[2];
    *(unsigned int *)(part + 0x3C) = 0x41F00000;   /* 30.0f, overwriting stage[3] */
    return part;
}

/* vaPartType35SpawnTwoPhaseScaleFade  101 instructions
 * contract : (const float *position, short lifetime, unsigned int color,
 *             long long seedMode, unsigned char flag, const unsigned int *extra,
 *             int scaleInt, float heightA, float heightB, unsigned int rate) -> void *
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : ten parameters recovered from register use
 *
 * ## IT IS TYPE 4e WITH A DIFFERENT TAIL
 *
 * The first two thirds are identical to `vaPartType4eSpawnTwoPhaseSourceFade`: same
 * three-mode seed (`0`, `0x20`, or a draw), same `+0x28`/`+0x20`/`+0x2a`/`+0x24`/`+0x2b`
 * stores, same doubled height scaling. Where 4e then looks up a source moby's state object,
 * this one copies three words from an `extra` array and writes a rate at `+0x38`.
 *
 * A fifth near-twin, but a partial one -- the shared prefix is about sixty instructions.
 *
 * ## THE Z POSITION IS NUDGED UP BY 0.05 AFTER THE QUAD COPY
 *
 * `+0x18 += 0.05` in the *world* scale, so about a twentieth of a unit. The only spawner that
 * offsets its own position, and it does so by reading the field back rather than adding
 * before the store.
 *
 * ## Its texture frame is shared with type 3c
 *
 * Both dereference `0x2930ac`. The only frame pointer used by two different particle types.
 */
void *vaPartType35SpawnTwoPhaseScaleFade_Metropolis(const float *position, short lifetime,
                                                    unsigned int color,
                                                    long long seedMode,
                                                    unsigned char flag,
                                                    const unsigned int *extra,
                                                    int scaleInt, float heightA,
                                                    float heightB, unsigned int rate)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x35);

    if (part == 0) {
        return part;
    }

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(float *)(part + 0x1C) = (float)scaleInt;
    part[PART_BLEND] = 0x48;
    *(unsigned int *)(part + PART_COLOR) = color;
    part[PART_RENDER] = 0x20;
    part[PART_FLAGS1] = 0;
    *(float *)(part + 0x18) = *(float *)(part + 0x18) + 0.05f;
    *(short *)(part + PART_LIFETIME) = lifetime;
    part[PART_TEXFRAME] = *g_partType35TexFrame;
    *(float *)(part + PART_HEIGHT) = heightA * WORLD_SCALE;

    if (seedMode == 0) {
        part[PART_SEED] = 0;
    } else if (seedMode == 1) {
        part[PART_SEED] = 0x20;
    } else {
        part[PART_SEED] = (unsigned char)randomIntMod_Metropolis(0xFF);
    }

    *(short *)(part + 0x28) = lifetime;
    *(unsigned int *)(part + 0x20) = *(unsigned int *)(part + PART_HEIGHT);
    part[0x2A] = flag;
    *(float *)(part + 0x24) = heightB * WORLD_SCALE;
    part[0x2B] = (unsigned char)(color >> 24);
    *(unsigned int *)(part + 0x38) = rate;
    *(unsigned int *)(part + 0x2C) = extra[0];
    *(unsigned int *)(part + 0x30) = extra[1];
    *(unsigned int *)(part + 0x34) = extra[2];

    return part;
}

/* vaPartType61SpawnAlphaMoveWorldOffset  99 instructions
 * contract : (const float *position, const unsigned int *target, int lifetime,
 *             unsigned int rgb, unsigned char flag, int alphaStart, int alphaEnd,
 *             int texIndex, float heightStart, float heightEnd, unsigned int extra)
 *            -> void *
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : eleven parameters recovered from register use
 *
 * ## IT STORES A FUNCTION POINTER IN THE PARTICLE
 *
 * `+0x3c = vaPartType61UpdateAlphaMoveWorldOffset` -- the **only** spawner in the cluster
 * that writes its own updater's address into the slot every other type uses for a float.
 *
 * That matters for the dispatch in `vaUpdateParts`, which indexes a table by the type byte:
 * type 61 evidently gets a shared trampoline that then calls through `+0x3c`. Nothing else in
 * the reconstructed set does this, so the field's type is per-type, not global.
 *
 * ## TWO PER-FRAME DELTAS ARE PRECOMPUTED BY DIVISION
 *
 *     +0x30 = (heightEnd - heightStart) / lifetime      -- a float step
 *     +0x34 = (alphaEnd  - alphaStart)  / lifetime      -- an *integer* step, stored as char
 *
 * The alpha division is integer, so a span smaller than the lifetime truncates to zero and the
 * alpha never moves. The float step has no such floor.
 *
 * ## The alpha is packed into the colour rather than kept separate
 *
 * `colour = (alphaStart << 24) | rgb`, where every other spawner takes one packed value.
 * Type 2c splits them the same way -- these two are the exceptions.
 *
 * ## The texture index is a raw table offset with no bound
 *
 * `table[texIndex]`, unlike type 10's wrap-at-3 or type 42's masked coin flip.
 */
void *vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(const float *position,
                                                       const unsigned int *target,
                                                       int lifetime, unsigned int rgb,
                                                       unsigned char flag, int alphaStart,
                                                       int alphaEnd, int texIndex,
                                                       float heightStart, float heightEnd,
                                                       unsigned int extra)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x61);

    if (part == 0) {
        return part;
    }

    part[PART_FLAGS1] = 0;
    *(float *)(part + PART_HEIGHT) = heightStart;
    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    part[PART_RENDER] = 0x44;
    part[PART_BLEND] = 0x48;
    *(unsigned int *)(part + PART_COLOR) = (unsigned int)(alphaStart << 24) | rgb;
    part[PART_SEED] = (unsigned char)randomIntMod_Metropolis(0xFF);
    *(short *)(part + PART_LIFETIME) = (short)lifetime;
    part[PART_TEXFRAME] = g_partType61TexTable[texIndex];

    *(unsigned int *)(part + 0x20) = target[0];
    *(unsigned int *)(part + 0x24) = target[1];
    *(void **)(part + 0x3C) = (void *)vaPartType61UpdateAlphaMoveWorldOffset_Metropolis;
    *(unsigned int *)(part + 0x28) = target[2];
    *(unsigned int *)(part + 0x2C) = extra;
    part[0x35] = flag;
    *(float *)(part + 0x30) = (heightEnd - heightStart) / (float)lifetime;
    part[0x34] = (unsigned char)((alphaEnd - alphaStart) / lifetime);

    return part;
}
