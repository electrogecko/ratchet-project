/* Particle spawners for types 19, 2a, 4e and 52 (Task 13, semantic reconstruction --
 * not linked).
 *
 * ## TYPES 2a AND 52 ARE THE FOURTH TWIN PAIR IN THIS CLUSTER
 *
 * `0x4907a0` and `0x494c90` are instruction-for-instruction identical except for the part
 * type and the texture table address (`0x293008` versus `0x293120`). Not one field of
 * behaviour differs.
 *
 * The cluster now has four such pairs -- `vaWidgetSetVisible`/`vaWidgetSetLocalFlag40`
 * (one flag constant), part types `2d`/`42` (texture selection), part types `0f`/`5b` (four
 * small differences), and these two (nothing but the table). Whatever generated this code
 * duplicated whole functions rather than parameterising them, and each copy must be emitted.
 */
#include "uya_overlay_types.h"

extern void *vaAllocPart_Metropolis(int type);
extern int randomNext_Metropolis(void);
extern int randomIntMod_Metropolis(int modulus);
extern float randomFloatRange_Metropolis(float lo, float hi);
extern int packColorRgba8_Metropolis(float r, float g, float b, float a);
extern void *mobyGetPVarStateObject_Metropolis(void *moby);

extern unsigned char *g_partType2aTexTable;   /* 0x293008, eight entries */
extern unsigned char *g_partType52TexTable;   /* 0x293120, eight entries */
extern unsigned char *g_partType19TexFrame;   /* 0x29303c */
extern unsigned char *g_partType4eTexFrame;   /* 0x293110 */

#define PART_FLAGS1   0x01
#define PART_TEXFRAME 0x02
#define PART_BLEND    0x03
#define PART_COLOR    0x04
#define PART_SEED     0x08
#define PART_RENDER   0x09
#define PART_LIFETIME 0x0A
#define PART_HEIGHT   0x0C

#define WORLD_SCALE 210000.0f

/* Shared body of types 2a and 52 -- written out separately below, as in the original. */

/* vaPartType2aSpawnTextureFrameDamped  91 instructions
 * contract : (const float *position, const float *velocity, unsigned char mode,
 *             unsigned int extra) -> void *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `packColorRgba8`'s argument count is uncertain -- Ghidra shows two floats and
 *            the emitted call sets `$f12`/`$f13`; the other two may be left over in
 *            `$f14`/`$f15`
 *
 * ## THE TEXTURE IS ONE OF EIGHT, PICKED BY THREE BITS OF THE RNG
 *
 * `table[randomNext() & 7]` -- the widest texture table in the cluster. Every other spawner
 * uses a fixed frame, a two-entry table, or a caller-supplied index.
 *
 * ## `mode < 5` AND `mode >= 5` GIVE OPPOSITE RANDOMISATION
 *
 * Below 5: a **random** height from `randomFloatRange(7000, ...)` and a **random** lifetime,
 * `0x12 - (randomNext() % 15)`, i.e. 4 to 18 frames.
 * At 5 or above: a **fixed** lifetime of `0x12` and a fixed height of `10000.0`
 * (`0x461c4000`).
 *
 * So the mode byte does not select a variant of the same thing -- it switches the particle
 * between randomised and deterministic.
 *
 * ## The seed is a float draw scaled by 256 and truncated
 *
 * `(char)(int)(draw * 256.0)`, with the raw draw also kept at `+0x30`. The same
 * one-draw-two-fields shape as type 2e, but scaled rather than stored twice directly.
 *
 * ## Two halfwords are explicitly zeroed
 *
 * `+0x34` and `+0x36`, adjacent, written as two separate `sh` of zero rather than one `sw`.
 */
void *vaPartType2aSpawnTextureFrameDamped_Metropolis(const float *position,
                                                     const float *velocity,
                                                     unsigned char mode,
                                                     unsigned int extra)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x2A);
    float draw;

    if (part == 0) {
        return part;
    }

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(long long *)(part + 0x20) = *(long long *)&velocity[0];
    *(long long *)(part + 0x28) = *(long long *)&velocity[2];

    *(int *)(part + PART_COLOR) = packColorRgba8_Metropolis(0.7f, 0.7f, 0.0f, 0.0f);
    part[PART_FLAGS1] = 0;
    part[PART_BLEND] = 0x44;
    part[PART_RENDER] = 0x44;

    draw = randomFloatRange_Metropolis(0.0f, 0.0f);
    *(float *)(part + 0x30) = draw;
    part[PART_SEED] = (unsigned char)(int)(draw * 256.0f);
    part[PART_TEXFRAME] = g_partType2aTexTable[(unsigned int)randomNext_Metropolis() & 7];

    part[0x38] = mode;
    *(short *)(part + 0x34) = 0;
    *(short *)(part + 0x36) = 0;

    if (mode < 5) {
        *(float *)(part + PART_HEIGHT) = randomFloatRange_Metropolis(7000.0f, 0.0f);
        *(short *)(part + PART_LIFETIME) =
            (short)(0x12 - (randomNext_Metropolis() % 0xF));
    } else {
        *(short *)(part + PART_LIFETIME) = 0x12;
        *(float *)(part + PART_HEIGHT) = 10000.0f;
    }
    *(unsigned int *)(part + 0x3C) = extra;

    return part;
}

/* vaPartType52SpawnTextureFrameDamped  91 instructions
 * contract : (const float *position, const float *velocity, unsigned char mode,
 *             unsigned int extra) -> void *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : as above
 *
 * Identical to type 2a but for the texture table. See the file header.
 */
void *vaPartType52SpawnTextureFrameDamped_Metropolis(const float *position,
                                                     const float *velocity,
                                                     unsigned char mode,
                                                     unsigned int extra)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x52);
    float draw;

    if (part == 0) {
        return part;
    }

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(long long *)(part + 0x20) = *(long long *)&velocity[0];
    *(long long *)(part + 0x28) = *(long long *)&velocity[2];

    *(int *)(part + PART_COLOR) = packColorRgba8_Metropolis(0.7f, 0.7f, 0.0f, 0.0f);
    part[PART_FLAGS1] = 0;
    part[PART_BLEND] = 0x44;
    part[PART_RENDER] = 0x44;

    draw = randomFloatRange_Metropolis(0.0f, 0.0f);
    *(float *)(part + 0x30) = draw;
    part[PART_SEED] = (unsigned char)(int)(draw * 256.0f);
    part[PART_TEXFRAME] = g_partType52TexTable[(unsigned int)randomNext_Metropolis() & 7];

    part[0x38] = mode;
    *(short *)(part + 0x34) = 0;
    *(short *)(part + 0x36) = 0;

    if (mode < 5) {
        *(float *)(part + PART_HEIGHT) = randomFloatRange_Metropolis(7000.0f, 0.0f);
        *(short *)(part + PART_LIFETIME) =
            (short)(0x12 - (randomNext_Metropolis() % 0xF));
    } else {
        *(short *)(part + PART_LIFETIME) = 0x12;
        *(float *)(part + PART_HEIGHT) = 10000.0f;
    }
    *(unsigned int *)(part + 0x3C) = extra;

    return part;
}

/* vaPartType19SpawnCollisionColorFade  94 instructions
 * contract : (float height, const float *position, const float *velocity, long long sign,
 *             float rate) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `packColorRgba8`'s arity as above
 *
 * ## THE `sign` ARGUMENT ONLY FLIPS THREE FLOATS BETWEEN +1 AND -1
 *
 * Both arms call `packColorRgba8(1.0, 1.0, ...)` identically and write the same colour; the
 * only difference is `0x3f800000` versus `0xbf800000` at `+0x30`, `+0x34` and `+0x38`. So
 * the whole branch exists to negate a unit vector, and roughly twenty of the ninety-four
 * instructions are duplicated across it.
 *
 * ## A NEGATIVE HEIGHT MEANS "PICK ONE FOR ME"
 *
 * `if (height < 0.0) height = randomFloatRange(5000.0, ...)`. A sentinel encoded as a sign
 * rather than a magic value -- distinct from the `0xffffffff` colour sentinel in types 2d
 * and 42 and the `-1` blend/index sentinels in 0f and 5b. **Four different sentinel
 * conventions across one particle system.**
 *
 * ## The lifetime is a fixed 80 frames
 *
 * `0x50` -- by far the longest hard-coded lifetime in the cluster; types 2d and 42 use 4,
 * 2e uses 5, 0d uses 10.
 *
 * ## The seed is zeroed rather than drawn
 *
 * The only spawner here that does not randomise `+0x08`.
 */
void vaPartType19SpawnCollisionColorFade_Metropolis(float height, const float *position,
                                                    const float *velocity, long long sign,
                                                    float rate)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x19);

    if (part == 0) {
        return;
    }

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];

    if (sign == 0) {
        *(int *)(part + PART_COLOR) = packColorRgba8_Metropolis(1.0f, 1.0f, 0.0f, 0.0f);
        *(unsigned int *)(part + 0x38) = 0x3F800000;
        *(unsigned int *)(part + 0x30) = 0x3F800000;
        *(unsigned int *)(part + 0x34) = 0x3F800000;
    } else {
        *(int *)(part + PART_COLOR) = packColorRgba8_Metropolis(1.0f, 1.0f, 0.0f, 0.0f);
        *(unsigned int *)(part + 0x38) = 0xBF800000;
        *(unsigned int *)(part + 0x30) = 0xBF800000;
        *(unsigned int *)(part + 0x34) = 0xBF800000;
    }

    part[PART_RENDER] = 0x44;
    part[PART_BLEND] = 0x48;
    part[PART_FLAGS1] = 0;

    if (height < 0.0f) {
        *(float *)(part + PART_HEIGHT) = randomFloatRange_Metropolis(5000.0f, 0.0f);
    } else {
        *(float *)(part + PART_HEIGHT) = height;
    }

    part[PART_SEED] = 0;
    part[PART_TEXFRAME] = *g_partType19TexFrame;
    *(unsigned int *)(part + 0x3C) = 0x3F19999A;   /* 0.6f */
    *(short *)(part + PART_LIFETIME) = 0x50;
    *(long long *)(part + 0x20) = *(long long *)&velocity[0];
    *(long long *)(part + 0x28) = *(long long *)&velocity[2];
    *(float *)(part + 0x2C) = rate;
}

/* vaPartType4eSpawnTwoPhaseSourceFade  94 instructions
 * contract : (const float *position, short lifetime, unsigned int color, long long seedMode,
 *             unsigned char flag, const unsigned int *extra, void *sourceMoby,
 *             float heightA, float heightB) -> void *
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : nine parameters recovered from register use; the tail past `+0x30` is
 *            truncated in the export and reconstructed from the visible stores
 *
 * ## THE SEED HAS THREE MODES, TWO OF THEM CONSTANT
 *
 *     seedMode == 0  -> seed = 0
 *     seedMode == 1  -> seed = 0x20
 *     otherwise      -> seed = randomIntMod(0xff)
 *
 * Two literal values and one draw, selected by an argument. Every other spawner either always
 * draws or always writes a constant.
 *
 * ## IT TRACKS A SOURCE MOBY THROUGH ITS STATE OBJECT
 *
 * `+0x38` holds the moby and `+0x3c` a word copied from `mobyGetPVarStateObject(moby) + 0x10`.
 * A **null state object leaves `+0x3c` at zero**, which was written just above, so the
 * fallback is a pre-set default rather than a branch.
 *
 * The `goto` in the export reflects that both the null-object path and the no-moby path fall
 * into the same continuation.
 *
 * ## Two heights are scaled by 210000 and one is copied into a second field
 *
 * `+0x0c = heightA * 210000` and `+0x24 = heightB * 210000`, with `+0x20` taking a copy of
 * `+0x0c` -- read back from memory rather than reusing the register.
 *
 * ## The alpha byte is extracted into `+0x2b`
 *
 * `(char)(color >> 24)`, the same "keep the original alpha" idiom as types 0d and 7c.
 */
void *vaPartType4eSpawnTwoPhaseSourceFade_Metropolis(const float *position, short lifetime,
                                                     unsigned int color,
                                                     long long seedMode,
                                                     unsigned char flag,
                                                     const unsigned int *extra,
                                                     void *sourceMoby, float heightA,
                                                     float heightB)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x4E);
    unsigned char *stateObj;

    if (part == 0) {
        return 0;
    }

    part[PART_BLEND] = 0x48;
    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    part[PART_RENDER] = 0x24;
    *(unsigned int *)(part + PART_COLOR) = color;
    part[PART_FLAGS1] = 0;
    *(short *)(part + PART_LIFETIME) = lifetime;
    part[PART_TEXFRAME] = *g_partType4eTexFrame;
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
    *(void **)(part + 0x38) = sourceMoby;
    *(unsigned int *)(part + 0x3C) = 0;

    if (sourceMoby != 0) {
        stateObj = (unsigned char *)mobyGetPVarStateObject_Metropolis(sourceMoby);
        if (stateObj != 0) {
            *(unsigned int *)(part + 0x3C) = *(unsigned int *)(stateObj + 0x10);
        }
    }
    *(unsigned int *)(part + 0x2C) = extra[0];
    *(unsigned int *)(part + 0x30) = extra[1];

    return part;
}
