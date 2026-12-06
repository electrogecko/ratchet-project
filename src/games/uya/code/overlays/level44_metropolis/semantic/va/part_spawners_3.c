/* Particle spawners for types 2c, 2d and 42 (Task 13, semantic reconstruction --
 * not linked).
 *
 * ## TYPES 2d AND 42 ARE NEAR-TWINS
 *
 * Both take a position, a colour with a `0xffffffff` "randomise me" sentinel and a height;
 * both hard-code a lifetime of 4, scale the height by 210000, and derive a horizontal
 * velocity from one random angle and one random speed. They differ in exactly two things:
 *
 * - **42 picks its texture frame from a two-entry table** using a random bit
 *   (`randomIntMod(0x100) & 1`), where 2d dereferences a fixed pointer.
 * - **2d stores an extra caller word** at `+0x34`, which 42 leaves untouched.
 *
 * Everything else -- the flag byte, the render byte, the blend, the sentinel handling, the
 * `randomFloatRange(0.0015, ...)` speed, the zeroed `+0x28` -- is identical. Two definitions,
 * not one parameterised function.
 */
#include "uya_overlay_types.h"

extern void *vaAllocPart_Metropolis(int type);
extern int randomNext_Metropolis(void);
extern int randomIntMod_Metropolis(int modulus);
extern float randomFloatRange_Metropolis(float lo, float hi);
extern float randomAngleRadians_Metropolis(void);
extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);

extern unsigned char *g_partType2cTexFrame;   /* 0x293088 */
extern unsigned char *g_partType2dTexFrame;   /* 0x29308c */
extern unsigned char *g_partType42TexFrames;  /* 0x2930e0, two entries */

#define PART_FLAGS1   0x01
#define PART_TEXFRAME 0x02
#define PART_BLEND    0x03
#define PART_COLOR    0x04
#define PART_SEED     0x08
#define PART_RENDER   0x09
#define PART_LIFETIME 0x0A
#define PART_HEIGHT   0x0C

#define WORLD_SCALE 210000.0f
#define COLOR_RANDOMISE 0xFFFFFFFFu

/* vaPartType2cSpawnFadeScaleLifetime  83 instructions
 * contract : (const float *position, const unsigned int *target, short lifetime,
 *             int alpha, unsigned int rgb, unsigned char flag,
 *             float a, float b, float c, float d, float e) -> void *
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : eleven parameters across `$4`-`$8` and `$f12`-`$f16`; each register's
 *            destination field is exact, the declaration order is the ABI's
 *
 * ## THE COLOUR IS ASSEMBLED FROM TWO SEPARATE PARAMETERS
 *
 * `(alpha << 24) | rgb` -- the alpha arrives as its own int in `$7` and the RGB as a packed
 * value in `$8`. Every other spawner in the cluster takes one packed colour.
 *
 * ## AND THEN THE RGB IS UNPACKED AGAIN INTO THREE BYTES
 *
 * `+0x31`, `+0x32`, `+0x33` take `rgb`, `rgb >> 8` and `rgb >> 16` -- so the same three
 * channels are stored once packed at `+0x04` and once byte-wise, in the reverse order the
 * stores appear (`0x32` and `0x33` are written before `0x31`).
 *
 * ## The lifetime is stored twice, as a short and as a short
 *
 * `+0x0a` and `+0x3c`, both from `$6`. Alongside `+0x3e` taking `(short)alpha`, so the
 * particle keeps its original alpha and lifetime for the updater to interpolate against.
 *
 * ## The target vector is copied as three words, `w` replaced by a float parameter
 *
 * The same shape as `vaPartType3cSpawnCollisionColorFade` -- `+0x20`/`+0x24`/`+0x28` from the
 * target and `+0x2c` from `$f15` instead of the fourth lane.
 */
void *vaPartType2cSpawnFadeScaleLifetime_Metropolis(const float *position,
                                                    const unsigned int *target,
                                                    short lifetime, int alpha,
                                                    unsigned int rgb, unsigned char flag,
                                                    float a, float b, float c, float d,
                                                    float e)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x2C);

    if (part == 0) {
        return part;
    }

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(float *)(part + PART_HEIGHT) = a;
    *(float *)(part + 0x1C) = e;
    part[PART_FLAGS1] = 0;
    *(unsigned int *)(part + PART_COLOR) = (unsigned int)(alpha << 24) | rgb;
    part[PART_RENDER] = 0x44;
    part[PART_BLEND] = 0x48;
    part[PART_SEED] = (unsigned char)randomIntMod_Metropolis(0xFF);
    *(short *)(part + PART_LIFETIME) = lifetime;
    part[PART_TEXFRAME] = *g_partType2cTexFrame;

    *(unsigned int *)(part + 0x20) = target[0];
    *(unsigned int *)(part + 0x24) = target[1];
    *(float *)(part + 0x2C) = d;
    *(unsigned int *)(part + 0x28) = target[2];
    part[0x30] = flag;
    *(float *)(part + 0x34) = b;
    *(float *)(part + 0x38) = c;
    part[0x32] = (unsigned char)(rgb >> 8);
    part[0x33] = (unsigned char)(rgb >> 16);
    *(short *)(part + 0x3C) = lifetime;
    *(short *)(part + 0x3E) = (short)alpha;
    part[0x31] = (unsigned char)rgb;

    return part;
}

/* vaPartType2dSpawnMoveFadeAlpha  84 instructions
 * contract : (const float *position, unsigned int extra, unsigned int color,
 *             float height, float rate) -> void *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `randomFloatRange`'s upper bound is unattributed
 *
 * ## `0xffffffff` IS A "RANDOMISE ME" SENTINEL FOR THE COLOUR
 *
 * A caller passing all-ones gets `(randomIntMod(6) + 0x14) << 24 | 0x808080` -- alpha in
 * `0x14..0x19` over a fixed half-grey. A very dim, narrow band, and the same idea as type
 * 2e's `randomIntMod(10) + 0x26` except that one is unconditional.
 *
 * So three of the cluster's spawners randomise their alpha and each uses a different band.
 *
 * ## THE VELOCITY IS POLAR: ONE ANGLE, ONE SPEED, TWO COMPONENTS
 *
 * `randomAngleRadians()` and `randomFloatRange(0.0015, ...)`, then
 * `+0x20 = cos * speed` and `+0x24 = sin * speed`. Only x and z are set; `+0x28` is
 * explicitly zeroed, so the particle drifts horizontally with no vertical velocity.
 *
 * ## The sine is computed *after* two unrelated stores
 *
 * `vaFastSinf` is called, then `+0x34` and `+0x30` are written, and only then is its result
 * used at `+0x24`. The compiler filled the latency of the call's return.
 *
 * ## The lifetime is hard-coded to 4
 *
 * Four frames, like type 2e's five. Neither takes it from the caller.
 */
void *vaPartType2dSpawnMoveFadeAlpha_Metropolis(const float *position, unsigned int extra,
                                                unsigned int color, float height,
                                                float rate)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x2D);
    float angle;
    float speed;
    float c;
    float s;

    if (part == 0) {
        return part;
    }

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];

    if (color == COLOR_RANDOMISE) {
        color = (unsigned int)((randomIntMod_Metropolis(6) + 0x14) << 24) | 0x808080;
    }
    *(unsigned int *)(part + PART_COLOR) = color;
    part[PART_FLAGS1] = 1;
    part[PART_RENDER] = 0x21;
    part[PART_BLEND] = 0x48;
    part[PART_TEXFRAME] = *g_partType2dTexFrame;
    part[PART_SEED] = (unsigned char)randomNext_Metropolis();
    *(short *)(part + PART_LIFETIME) = 4;
    *(float *)(part + PART_HEIGHT) = height * WORLD_SCALE;

    angle = randomAngleRadians_Metropolis();
    speed = randomFloatRange_Metropolis(0.0015f, 0.0f);
    c = vaFastCosf_Metropolis(angle);
    *(float *)(part + 0x20) = c * speed;
    s = vaFastSinf_Metropolis(angle);
    *(unsigned int *)(part + 0x34) = extra;
    *(float *)(part + 0x30) = rate;
    *(int *)(part + 0x28) = 0;
    *(float *)(part + 0x24) = s * speed;

    return part;
}

/* vaPartType42SpawnMoveFadeAlpha  87 instructions
 * contract : (const float *position, unsigned int color, float height, float rate)
 *            -> void *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `randomFloatRange`'s upper bound is unattributed
 *
 * ## THE ONLY DIFFERENCE FROM TYPE 2d THAT COSTS INSTRUCTIONS
 *
 * `randomIntMod(0x100) & 1` picks between two entries of a texture table -- and note the
 * *inverted* mapping: an **even** draw takes `table[1]` and an odd one takes `table[0]`.
 *
 * Drawing modulo 256 and then testing one bit is a roundabout way to flip a coin;
 * `randomIntMod(2)` is what types 0d and 04 use for the same purpose.
 *
 * ## It drops type 2d's `+0x34` store
 *
 * Three instructions fewer there, three more for the texture pick. See the file header for
 * the full comparison.
 */
void *vaPartType42SpawnMoveFadeAlpha_Metropolis(const float *position, unsigned int color,
                                                float height, float rate)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x42);
    unsigned int draw;
    float angle;
    float speed;
    float c;
    float s;

    if (part == 0) {
        return part;
    }

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];

    if (color == COLOR_RANDOMISE) {
        color = (unsigned int)((randomIntMod_Metropolis(6) + 0x14) << 24) | 0x808080;
    }
    *(unsigned int *)(part + PART_COLOR) = color;
    part[PART_RENDER] = 0x21;
    part[PART_BLEND] = 0x48;
    part[PART_FLAGS1] = 1;

    draw = (unsigned int)randomIntMod_Metropolis(0x100);
    if ((draw & 1) == 0) {
        part[PART_TEXFRAME] = g_partType42TexFrames[1];
    } else {
        part[PART_TEXFRAME] = g_partType42TexFrames[0];
    }

    part[PART_SEED] = (unsigned char)randomNext_Metropolis();
    *(short *)(part + PART_LIFETIME) = 4;
    *(float *)(part + PART_HEIGHT) = height * WORLD_SCALE;

    angle = randomAngleRadians_Metropolis();
    speed = randomFloatRange_Metropolis(0.0015f, 0.0f);
    c = vaFastCosf_Metropolis(angle);
    *(float *)(part + 0x20) = c * speed;
    s = vaFastSinf_Metropolis(angle);
    *(float *)(part + 0x30) = rate;
    *(int *)(part + 0x28) = 0;
    *(float *)(part + 0x24) = s * speed;

    return part;
}
