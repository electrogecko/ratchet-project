/* The last six particle spawners: types 28, 43, 55, 66, 79 and 7f
 * (Task 13, semantic reconstruction -- not linked).
 *
 * ## TYPES 63, 79 AND 66 ARE A TRIPLE
 *
 * `vaPartType63SpawnDampedVelocity` (batch 87), `...79...` and `...66...` share the same
 * seventeen-store body: five random draws, `+0x38 = height + height` written as an addition,
 * a quarter-lifetime short at `+0x34`, a 0..3 index at `+0x36`, and an angle at `+0x3c`.
 *
 * | | 63 | 79 | 66 |
 * |---|---|---|---|
 * | blend | `0x44` | `randomIntMod(4) ? 0x48 : 0x44` | `0x44` |
 * | height draw | `0.05` | `0.05` | `0.03` |
 * | rate draw | `0.6` | `0.6` | `4.6` |
 * | extra | -- | -- | collision sample into `+0x30` |
 *
 * That is the fifth duplicated group in the cluster and the first with three members.
 */
#include "uya_overlay_types.h"

extern void *vaAllocPart_Metropolis(int type);
extern int randomNext_Metropolis(void);
extern int randomIntMod_Metropolis(int modulus);
extern int randomIntRangeInclusive_Metropolis(int lo, int hi);
extern float randomFloatRange_Metropolis(float lo, float hi);
extern float randomAngleRadians_Metropolis(void);
extern int packColorRgba8_Metropolis(float r, float g, float b, float a);
extern unsigned int collSampleRaisedPointLineHit_Metropolis(float h, const float *pos,
                                                            int a, int b);

extern unsigned char *g_partType2aTexTable;   /* 0x293008 -- shared with types 2a and 28 */
extern unsigned char *g_partType43TexPair;    /* 0x2930e4, two entries */
extern unsigned char *g_partType55TexFrame;   /* 0x29312c */
extern unsigned char *g_partType66TexFrame;   /* 0x293170 */
extern unsigned char *g_partType79TexFrame;   /* 0x2931bc */
extern unsigned char *g_partType7fTexTable;   /* 0x2931d4 */

#define PART_FLAGS1   0x01
#define PART_TEXFRAME 0x02
#define PART_BLEND    0x03
#define PART_COLOR    0x04
#define PART_SEED     0x08
#define PART_RENDER   0x09
#define PART_LIFETIME 0x0A
#define PART_HEIGHT   0x0C

#define WORLD_SCALE 210000.0f

/* vaPartType79SpawnDampedVelocity  82 instructions
 * contract : (const float *position, const float *velocity, int lifetime) -> void *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : two `randomFloatRange` upper bounds unattributed
 *
 * ## THE BLEND MODE IS A ONE-IN-FOUR COIN FLIP
 *
 * `randomIntMod(4) != 0 ? 0x48 : 0x44` -- so a quarter of these draw with the 0x44 blend and
 * the rest with 0x48. The only spawner in the cluster whose blend is *randomised* rather than
 * fixed or caller-chosen (types 04 and 40 let the caller pick).
 */
void *vaPartType79SpawnDampedVelocity_Metropolis(const float *position,
                                                 const float *velocity, int lifetime)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x79);
    float draw;

    if (part == 0) {
        return part;
    }

    part[PART_RENDER] = 0x42;
    part[PART_BLEND] = (randomIntMod_Metropolis(4) != 0) ? 0x48 : 0x44;
    part[PART_FLAGS1] = 0;
    part[PART_TEXFRAME] = *g_partType79TexFrame;

    draw = randomFloatRange_Metropolis(0.05f, 0.0f);
    *(float *)(part + PART_HEIGHT) = draw * WORLD_SCALE;
    part[PART_SEED] = (unsigned char)randomIntMod_Metropolis(0xFF);
    *(short *)(part + PART_LIFETIME) = (short)lifetime;

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(long long *)(part + 0x20) = *(long long *)&velocity[0];
    *(long long *)(part + 0x28) = *(long long *)&velocity[2];

    draw = randomFloatRange_Metropolis(0.6f, 0.0f);
    *(float *)(part + 0x2C) = draw * 0.00027777778f;
    *(float *)(part + 0x38) =
        *(float *)(part + PART_HEIGHT) + *(float *)(part + PART_HEIGHT);
    *(short *)(part + 0x36) = (short)randomIntRangeInclusive_Metropolis(0, 3);
    *(short *)(part + 0x34) = (short)(lifetime / 2);
    *(float *)(part + 0x3C) = randomAngleRadians_Metropolis();

    return part;
}

/* vaPartType66SpawnDampedVelocity  88 instructions
 * contract : (const float *position, const float *velocity, int lifetime) -> void *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : two `randomFloatRange` upper bounds unattributed
 *
 * ## IT SAMPLES THE COLLISION WORLD AT SPAWN TIME
 *
 * `collSampleRaisedPointLineHit(0.5f, part + 0x10, 0, 0)` into `+0x30`, using the position it
 * has just stored rather than the parameter. So this particle caches a ground or surface
 * result once and the updater never re-queries -- unlike type 22, which projects at spawn
 * through a different helper.
 *
 * Its rate draw also starts at **4.6** where its two siblings use 0.6, an order of magnitude
 * apart through the same `1/3600` conversion.
 */
void *vaPartType66SpawnDampedVelocity_Metropolis(const float *position,
                                                 const float *velocity, int lifetime)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x66);
    float draw;

    if (part == 0) {
        return part;
    }

    part[PART_RENDER] = 0x42;
    part[PART_BLEND] = 0x44;
    part[PART_FLAGS1] = 0;
    part[PART_TEXFRAME] = *g_partType66TexFrame;

    draw = randomFloatRange_Metropolis(0.03f, 0.0f);
    *(float *)(part + PART_HEIGHT) = draw * WORLD_SCALE;
    part[PART_SEED] = (unsigned char)randomIntMod_Metropolis(0xFF);
    *(short *)(part + PART_LIFETIME) = (short)lifetime;

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(long long *)(part + 0x20) = *(long long *)&velocity[0];
    *(long long *)(part + 0x28) = *(long long *)&velocity[2];

    draw = randomFloatRange_Metropolis(4.6f, 0.0f);
    *(float *)(part + 0x2C) = draw * 0.00027777778f;
    *(float *)(part + 0x38) =
        *(float *)(part + PART_HEIGHT) + *(float *)(part + PART_HEIGHT);
    *(short *)(part + 0x36) = (short)randomIntRangeInclusive_Metropolis(0, 3);
    *(short *)(part + 0x34) = (short)(lifetime / 2);
    *(float *)(part + 0x3C) = randomAngleRadians_Metropolis();

    *(unsigned int *)(part + 0x30) = collSampleRaisedPointLineHit_Metropolis(
        0.5f, (const float *)(part + 0x10), 0, 0);

    return part;
}

/* vaPartType43SpawnColorStepChild  89 instructions
 * contract : (unsigned int owner, const float *position, int lifetime, int variant,
 *             unsigned int rgb, const unsigned int *target, float a, float b) -> void *
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : eight parameters recovered from register use
 *
 * ## THE VARIANT SELECTS A TEXTURE *AND* SUPPRESSES THE FADE STEP
 *
 * `variant == 0` takes `texPair[0]` **and** computes `+0x3a = 127 / lifetime`; any other
 * value takes `texPair[1]` and leaves that field alone. So only variant 0 fades -- the same
 * `127 / lifetime` step type 3e uses, with the same immortality above lifetime 127.
 *
 * ## THE COLOUR IS OR-ED WITH A FIXED 0x409b9b00
 *
 * `alphaAndFlags | 0x409b9b00` -- so the caller supplies only the low byte and the upper
 * three are fixed at alpha 0x40 over a grey-green. The only spawner that hard-codes RGB into
 * the OR rather than taking a packed colour.
 *
 * ## A NULL TARGET SKIPS THREE STORES BUT NOT THE LIFETIME
 *
 * Both arms of the null check end with the same `*(short *)(part + 10) = lifetime`, emitted
 * twice. The three-word target copy is the only difference.
 *
 * ## The height is a raw bit pattern, `0x474d1400` = 52500.0f
 *
 * Exactly a quarter of the 210000 world scale, written as an immediate rather than computed.
 */
void *vaPartType43SpawnColorStepChild_Metropolis(unsigned int owner, const float *position,
                                                 int lifetime, int variant,
                                                 unsigned int rgb,
                                                 const unsigned int *target, float a,
                                                 float b)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x43);

    if (part == 0) {
        return part;
    }

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(unsigned int *)(part + 0x2C) = owner;
    *(float *)(part + 0x30) = a;
    *(float *)(part + 0x34) = b;
    part[PART_FLAGS1] = 0;
    *(unsigned int *)(part + PART_COLOR) = rgb | 0x409B9B00;
    part[PART_RENDER] = 0x44;
    part[PART_BLEND] = 0x48;
    *(unsigned int *)(part + PART_HEIGHT) = 0x474D1400;   /* 52500.0f */
    part[PART_SEED] = (unsigned char)randomIntMod_Metropolis(0xFF);
    *(short *)(part + 0x3C) = (short)variant;
    *(short *)(part + 0x38) = 0;

    part[PART_TEXFRAME] = (variant == 0) ? g_partType43TexPair[0]
                                         : g_partType43TexPair[1];
    if (variant == 0) {
        *(short *)(part + 0x3A) = (short)(int)(127.0f / (float)lifetime);
    }

    if (target == 0) {
        *(short *)(part + PART_LIFETIME) = (short)lifetime;
    } else {
        *(unsigned int *)(part + 0x20) = target[0];
        *(unsigned int *)(part + 0x24) = target[1];
        *(unsigned int *)(part + 0x28) = target[2];
        *(short *)(part + PART_LIFETIME) = (short)lifetime;
    }
    return part;
}

/* vaPartType7fSpawnColorMoveFall  90 instructions
 * contract : (const float *position, const float *velocity, short lifetime,
 *             unsigned char flag, unsigned int a, unsigned int b, int texIndex,
 *             float heightStart, float heightEnd, float scale) -> void *
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : ten parameters recovered from register use
 *
 * ## TWO PRECOMPUTED RECIPROCALS FROM THE SAME LIFETIME
 *
 *     +0x2c = 1.0f / (short)lifetime          -- note the extra narrowing
 *     +0x30 = (heightEnd - heightStart) / lifetime
 *
 * The first casts through `short` before the divide and the second does not, so a lifetime
 * above 32767 would give the two different denominators.
 *
 * ## The scale is quantised to a short by multiplying by 128
 *
 * `(short)(int)(scale * 128.0f)` into `+0x36` -- an 8.7 fixed-point encoding, distinct from
 * the 32767 scaling type 55 uses below.
 */
void *vaPartType7fSpawnColorMoveFall_Metropolis(const float *position,
                                                const float *velocity, short lifetime,
                                                unsigned char flag, unsigned int a,
                                                unsigned int b, int texIndex,
                                                float heightStart, float heightEnd,
                                                float scale)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x7F);

    if (part == 0) {
        return part;
    }

    part[PART_FLAGS1] = 0;
    *(float *)(part + PART_HEIGHT) = heightStart;
    part[PART_RENDER] = 0x44;
    part[PART_BLEND] = 0x48;
    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    part[PART_SEED] = (unsigned char)randomIntMod_Metropolis(0xFF);
    *(short *)(part + PART_LIFETIME) = lifetime;
    part[PART_TEXFRAME] = g_partType7fTexTable[texIndex];

    *(long long *)(part + 0x20) = *(long long *)&velocity[0];
    *(long long *)(part + 0x28) = *(long long *)&velocity[2];
    part[0x34] = flag;
    *(float *)(part + 0x2C) = 1.0f / (float)(int)lifetime;
    *(float *)(part + 0x30) = (heightEnd - heightStart) / (float)lifetime;
    *(unsigned int *)(part + 0x38) = a;
    *(unsigned int *)(part + 0x3C) = b;
    *(short *)(part + 0x36) = (short)(int)(scale * 128.0f);

    return part;
}

/* vaPartType28SpawnTextureFrameDamped  113 instructions
 * contract : (const float *position, const float *velocity, unsigned char mode,
 *             unsigned int extra, unsigned char size, int renderSel) -> void *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `randomFloatRange`'s upper bound unattributed
 *
 * ## IT IS TYPE 2a WITH A COMPUTED RENDER BYTE AND A SIZE-SCALED HEIGHT
 *
 * Same eight-entry texture table (`0x293008`, shared with 2a), same `packColorRgba8(0.7, 0.7)`,
 * same `mode < 5` split between randomised and fixed. The differences:
 *
 * - the render byte is `((renderSel >> 5) << 4) + 4` rather than a literal `0x44` -- the same
 *   shape as type 3c's `+ 1`, with a different addend;
 * - both height arms scale by a caller-supplied `size` through `* 0.03125` (1/32), giving
 *   `size/32 * 21000` when randomised and `size/32 * 30000` when fixed. **Different
 *   constants on the two arms**, where type 2a uses one draw and one literal;
 * - the seed comes from the *angle* draw (`angle * 256`) rather than an independent one, and
 *   the angle itself is kept at `+0x30`.
 */
void *vaPartType28SpawnTextureFrameDamped_Metropolis(const float *position,
                                                     const float *velocity,
                                                     unsigned char mode,
                                                     unsigned int extra,
                                                     unsigned char size, int renderSel)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x28);
    float angle;

    if (part == 0) {
        return part;
    }

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(long long *)(part + 0x20) = *(long long *)&velocity[0];
    *(long long *)(part + 0x28) = *(long long *)&velocity[2];

    *(int *)(part + PART_COLOR) = packColorRgba8_Metropolis(0.7f, 0.7f, 0.0f, 0.0f);
    part[PART_FLAGS1] = 0;
    part[PART_RENDER] = (unsigned char)(((renderSel >> 5) << 4) + 4);
    part[PART_BLEND] = 0x44;

    angle = randomAngleRadians_Metropolis();
    *(float *)(part + 0x30) = angle;
    part[PART_SEED] = (unsigned char)(int)(angle * 256.0f);
    part[PART_TEXFRAME] = g_partType2aTexTable[(unsigned int)randomNext_Metropolis() & 7];

    part[0x39] = size;
    part[0x38] = mode;
    *(short *)(part + 0x34) = 0;
    *(short *)(part + 0x36) = 0;

    if (mode < 5) {
        *(float *)(part + PART_HEIGHT) = randomFloatRange_Metropolis(
            (float)size * 0.03125f * 21000.0f, 0.0f);
        *(short *)(part + PART_LIFETIME) =
            (short)(0x12 - (randomNext_Metropolis() % 0xF));
    } else {
        *(short *)(part + PART_LIFETIME) = 0x12;
        *(float *)(part + PART_HEIGHT) = (float)part[0x39] * 0.03125f * 30000.0f;
    }
    *(unsigned int *)(part + 0x3C) = extra;

    return part;
}

/* vaPartType55SpawnRepeatedOffsetBurst  117 instructions
 * contract : (float heightStart, unsigned int owner, const float *position,
 *             const unsigned int *target, long long lifetime, unsigned int rgb,
 *             unsigned char flag, int alphaStart, int alphaEnd, int scaleInt,
 *             float heightEnd) -> void *
 * confidence: medium
 * matchable: NO -- mechanical retail classes: sq-lq-callee-saved-frame; evidence: `lq` and `sq` — YES for data movement, NO for the register frame
 * risks    : eleven parameters recovered from register use
 *
 * ## THE ALPHA RAMP IS CLAMPED TO 1.0 AND THEN SCALED TO 32767
 *
 *     step = ((alphaEnd - alphaStart) / lifetime) * 0.05f;
 *     if (step > 1.0f) step = 1.0f;
 *     part[0x36] = (short)(step * 32767.0f);
 *
 * A 0..1 value quantised into a full signed short -- a 1.15 fixed-point encoding, where type
 * 7f above uses 8.7 for its scale. **Two fixed-point conventions in adjacent spawners.**
 *
 * The `* 0.05` is applied before the clamp, so the raw ratio may exceed 20 before it saturates.
 *
 * ## THE LIFETIME IS ABSOLUTE-VALUED BEFORE BEING STORED
 *
 * `if (lifetime < 1) lifetime = -lifetime;` -- but the *unnegated* value is what the two
 * divides above used. So a negative lifetime yields a negative rate and a positive duration.
 *
 * ## The alpha start is stored twice, packed and as a float
 *
 * `(alphaStart << 24) | rgb` at `+0x04` and `(float)alphaStart` at `+0x38`. The same split
 * colour convention as types 2c and 61.
 */
void *vaPartType55SpawnRepeatedOffsetBurst_Metropolis(float heightStart, unsigned int owner,
                                                      const float *position,
                                                      const unsigned int *target,
                                                      long long lifetime, unsigned int rgb,
                                                      unsigned char flag, int alphaStart,
                                                      int alphaEnd, int scaleInt,
                                                      float heightEnd)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x55);
    float step;
    long long span;

    if (part == 0) {
        return part;
    }

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    part[PART_FLAGS1] = 0;
    *(float *)(part + PART_HEIGHT) = heightStart;
    *(float *)(part + 0x1C) = (float)scaleInt;
    part[PART_BLEND] = 0x48;
    *(unsigned int *)(part + PART_COLOR) =
        (unsigned int)(alphaStart << 24) | rgb;
    part[PART_RENDER] = 0x44;
    part[PART_SEED] = (unsigned char)randomIntMod_Metropolis(0xFF);
    part[PART_TEXFRAME] = *g_partType55TexFrame;

    *(unsigned int *)(part + 0x20) = target[0];
    step = ((float)(alphaEnd - alphaStart) / (float)lifetime) * 0.05f;
    *(unsigned int *)(part + 0x24) = target[1];
    *(unsigned int *)(part + 0x2C) = owner;
    *(unsigned int *)(part + 0x28) = target[2];
    part[0x35] = flag;

    if (step > 1.0f) {
        step = 1.0f;
    }
    span = lifetime;
    if (span < 1) {
        span = -span;
    }
    *(float *)(part + 0x38) = (float)alphaStart;
    *(short *)(part + 0x36) = (short)(int)(step * 32767.0f);
    *(float *)(part + 0x30) = (heightEnd - heightStart) / (float)lifetime;
    *(short *)(part + PART_LIFETIME) = (short)span;

    return part;
}
