/* Particle spawners for types 16, 2e, 40, 63 and 6d (Task 13, semantic reconstruction --
 * not linked).
 *
 * ## THE SHARED WORLD SCALE IS 210000.0
 *
 * Four of the five multiply an incoming height by it, the fifth by `210000.0 * 2.5`. It is
 * the same constant `vaPartType34UpdateColorScaleLifetime` and
 * `vaPartType7dUpdateColorScaleFloorCull` use for their heights and floor test, so it is a
 * particle-system-wide unit conversion, not a per-type magic number.
 *
 * Note it is *not* the 1024 that `vaWorldSpaceToScreenSpace` uses. Particle heights and world
 * positions live in different fixed-point scales.
 *
 * ## `randomFloatRange`'s upper bound is in `$f13` and Ghidra never attributes it
 *
 * Every call below shows a lower bound and an unnamed `maxValue`. The lower bounds are exact;
 * the upper bounds are left as `0.0f` placeholders in these reconstructions and flagged in
 * each `risks:` line.
 */
#include "uya_overlay_types.h"

extern void *vaAllocPart_Metropolis(int type);
extern int randomNext_Metropolis(void);
extern int randomIntMod_Metropolis(int modulus);
extern int randomIntRangeInclusive_Metropolis(int lo, int hi);
extern float randomFloatRange_Metropolis(float lo, float hi);
extern float randomAngleRadians_Metropolis(void);
extern unsigned int vaColorLerpFunc_Metropolis(float t, unsigned int a, unsigned int b);

extern unsigned char *g_partType16TexFrame;   /* 0x293030 */
extern unsigned char *g_partType2eTexFrame;   /* 0x293090 */
extern unsigned char *g_partType40TexFrames;  /* 0x2930d8 */
extern unsigned char *g_partType63TexFrame;   /* 0x293164 */
extern unsigned char *g_partType6dTexFrame;   /* 0x29318c */

#define PART_FLAGS1   0x01
#define PART_TEXFRAME 0x02
#define PART_BLEND    0x03
#define PART_COLOR    0x04
#define PART_SEED     0x08
#define PART_RENDER   0x09
#define PART_LIFETIME 0x0A
#define PART_HEIGHT   0x0C

#define WORLD_SCALE 210000.0f

/* vaPartType2eSpawnRiseDampedFade  67 instructions
 * contract : (const float *position, const float *velocity, unsigned int extra,
 *             float height, unsigned int rate) -> void *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `randomFloatRange`'s upper bound is unattributed
 *
 * ## THE ALPHA IS RANDOMISED IN A TEN-STEP BAND ABOVE 0x26
 *
 * `(randomIntMod(10) + 0x26) << 24 | 0x808080` -- so every type-2e particle starts between
 * alpha 0x26 and 0x2f with a fixed half-grey RGB. A narrow band, deliberately dim.
 *
 * ## The lifetime is a hard-coded 5
 *
 * The only spawner in either file that does not take it from a parameter. So this type always
 * lives five frames regardless of the caller.
 *
 * ## One random draw is stored twice, as a float and as a rounded byte
 *
 * `+0x30` gets the raw `randomFloatRange` result and `+0x08` gets `(char)(int)` of the same
 * value. The seed and the rate are therefore correlated rather than independent -- unlike
 * every other spawner here, which draws them separately.
 *
 * ## `+0x01` is 1 here and 0 in every sibling
 *
 * Whatever that flag byte selects, type 2e is the exception.
 */
void *vaPartType2eSpawnRiseDampedFade_Metropolis(const float *position,
                                                 const float *velocity,
                                                 unsigned int extra, float height,
                                                 unsigned int rate)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x2E);
    float draw;

    if (part == 0) {
        return part;
    }

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];

    *(unsigned int *)(part + PART_COLOR) =
        (unsigned int)((randomIntMod_Metropolis(10) + 0x26) << 24) | 0x808080;
    part[PART_RENDER] = 0x21;
    part[PART_BLEND] = 0x48;
    part[PART_FLAGS1] = 1;
    *(short *)(part + PART_LIFETIME) = 5;
    part[PART_TEXFRAME] = *g_partType2eTexFrame;
    *(float *)(part + PART_HEIGHT) = height * WORLD_SCALE;
    *(long long *)(part + 0x20) = *(long long *)&velocity[0];
    *(long long *)(part + 0x28) = *(long long *)&velocity[2];

    draw = randomFloatRange_Metropolis(0.0f, 0.0f);
    *(float *)(part + 0x30) = draw;
    part[PART_SEED] = (unsigned char)(int)draw;
    *(unsigned int *)(part + 0x38) = extra;
    *(unsigned int *)(part + 0x34) = rate;

    return part;
}

/* vaPartType16Spawn  68 instructions
 * contract : (float height, const float *from, const float *to, unsigned int color,
 *             unsigned int endColor, int lifetime) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the lifetime arrives in `$t0`
 *
 * ## THE STARTING HEIGHT IS ONE FIFTH OF THE REQUESTED ONE
 *
 * `+0x0c = height * 0.2`, and the per-frame step at `+0x3c` is
 * `(height - height * 0.2) / lifetime` -- so the particle rises from a fifth of its target to
 * the full value over its life. The subtraction reads the field back rather than recomputing
 * `height * 0.8`.
 *
 * ## A damping constant is stored as a raw bit pattern
 *
 * `+0x2c = 0x39b4968d`, which is about `3.44e-4`. It is the only spawner here that writes a
 * hard-coded float into the rate slot instead of drawing one.
 *
 * ## No zero-lifetime guard, unlike types 08 and 15
 *
 * A zero lifetime divides by zero at `+0x3c`. The two spawners that *do* guard are the two
 * that check before allocating; this one allocates first.
 */
void vaPartType16Spawn_Metropolis(float height, const float *from, const float *to,
                                  unsigned int color, unsigned int endColor, int lifetime)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x16);

    if (part == 0) {
        return;
    }

    *(unsigned int *)(part + PART_COLOR) = color;
    part[PART_FLAGS1] = 0;
    part[PART_RENDER] = 0x74;
    part[PART_BLEND] = 0x44;
    *(float *)(part + PART_HEIGHT) = height * 0.2f;
    part[PART_SEED] = (unsigned char)randomNext_Metropolis();
    *(short *)(part + PART_LIFETIME) = (short)lifetime;
    part[PART_TEXFRAME] = *g_partType16TexFrame;
    *(short *)(part + 0x38) = (short)lifetime;
    *(unsigned int *)(part + 0x30) = color;
    *(unsigned int *)(part + 0x34) = endColor;
    *(float *)(part + 0x3C) =
        (height - *(float *)(part + PART_HEIGHT)) / (float)lifetime;
    *(long long *)(part + 0x20) = *(long long *)&to[0];
    *(long long *)(part + 0x28) = *(long long *)&to[2];
    *(long long *)(part + 0x10) = *(long long *)&from[0];
    *(long long *)(part + 0x18) = *(long long *)&from[2];
    *(unsigned int *)(part + 0x2C) = 0x39B4968D;
}

/* vaPartType6dSpawnDampedDrift  69 instructions
 * contract : (const float *position, const float *velocity, unsigned char blend,
 *             float height) -> void *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `randomFloatRange`'s upper bound is unattributed
 *
 * ## FOUR RANDOM DRAWS, AND THE ALPHA IS ONE OF THEM
 *
 * A seed byte from `randomIntMod(0xff)`, a lifetime from `randomIntRangeInclusive(5, 50)`, an
 * alpha from `randomIntRangeInclusive(0x40, 0x80)`, and a colour lerp position from
 * `randomFloatRange`. Nothing about this particle is caller-controlled except its position,
 * velocity, blend mode and height.
 *
 * ## The alpha is stored as an int at `+0x30` and then re-read to build the colour
 *
 * `colour = lerp(t, 0x103080, 0) | (part[0x30] << 24)`. So `+0x30` holds the alpha twice
 * over -- once as its own field and once inside the packed colour.
 *
 * ## The lerp runs from a blue-ish tint to black
 *
 * `0x103080` to `0x000000`, so `t` near 1 gives black. With `t` drawn uniformly the particles
 * are mostly dark.
 *
 * ## The height gets an extra 2.5x on top of the shared scale
 *
 * `height * 210000.0 * 2.5` -- the only spawner in either file with a second factor.
 */
void *vaPartType6dSpawnDampedDrift_Metropolis(const float *position,
                                              const float *velocity,
                                              unsigned char blend, float height)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x6D);
    float t;

    if (part == 0) {
        return part;
    }

    part[PART_BLEND] = blend;
    part[PART_FLAGS1] = 0;
    part[PART_RENDER] = 0x44;
    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];

    part[PART_SEED] = (unsigned char)randomIntMod_Metropolis(0xFF);
    *(short *)(part + PART_LIFETIME) =
        (short)randomIntRangeInclusive_Metropolis(5, 0x32);
    *(long long *)(part + 0x20) = *(long long *)&velocity[0];
    *(long long *)(part + 0x28) = *(long long *)&velocity[2];
    *(float *)(part + PART_HEIGHT) = height * WORLD_SCALE * 2.5f;
    *(int *)(part + 0x30) = randomIntRangeInclusive_Metropolis(0x40, 0x80);
    part[PART_TEXFRAME] = *g_partType6dTexFrame;

    t = randomFloatRange_Metropolis(0.0f, 0.0f);
    *(unsigned int *)(part + PART_COLOR) =
        vaColorLerpFunc_Metropolis(t, 0x103080, 0)
        | (unsigned int)(*(int *)(part + 0x30) << 24);

    return part;
}

/* vaPartType63SpawnDampedVelocity  78 instructions
 * contract : (const float *position, const float *velocity, int lifetime) -> void *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : both `randomFloatRange` upper bounds are unattributed
 *
 * ## THE MOST RANDOMISED SPAWNER IN THE CLUSTER -- FIVE DRAWS
 *
 * Height from `randomFloatRange(0.05, ...)`, seed from `randomIntMod(0xff)`, a rate from
 * `randomFloatRange(0.6, ...)`, a small index from `randomIntRangeInclusive(0, 3)`, and an
 * angle from `randomAngleRadians()`.
 *
 * ## `+0x38` IS TWICE THE HEIGHT, WRITTEN AS AN ADDITION
 *
 * `part[0x38] = part[0x0c] + part[0x0c]` -- the field is read back twice rather than the
 * product being kept in a register. The same doubling-as-addition idiom as
 * `vaPartType65UpdateOrbitSource`'s death bound.
 *
 * ## The rate carries a 1/3600 factor
 *
 * `randomFloatRange(0.6, ...) * 0.00027777778`. That constant is `1/3600`, so the drawn value
 * is a per-hour rate converted to per-frame -- or a degrees-to-something conversion. Either
 * way it is not the particle system's 210000 scale.
 *
 * ## The half-lifetime is stored separately
 *
 * `+0x34 = lifetime / 2` as a short, alongside the full lifetime at `+0x0a`. Signed division,
 * so an odd lifetime rounds toward zero.
 */
void *vaPartType63SpawnDampedVelocity_Metropolis(const float *position,
                                                 const float *velocity, int lifetime)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x63);
    float draw;

    if (part == 0) {
        return part;
    }

    part[PART_RENDER] = 0x42;
    part[PART_BLEND] = 0x44;
    part[PART_FLAGS1] = 0;
    part[PART_TEXFRAME] = *g_partType63TexFrame;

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

/* vaPartType40SpawnMoveFrameCull  72 instructions
 * contract : (const float *from, const float *to, short lifetime, unsigned int color,
 *             unsigned int extra, int solid, float height, unsigned int a,
 *             unsigned int b) -> void *
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : nine parameters recovered from register use across `$4`-`$9` and `$f12`-`$f14`;
 *            `randomFloatRange`'s upper bound is unattributed
 *
 * ## THE TEXTURE FRAME IS READ FROM TABLE INDEX 1, NOT 0
 *
 * `*(g_partType40TexFrames + 1)` -- every other spawner dereferences its table pointer
 * directly. So type 40 has at least two frames and always picks the second.
 *
 * ## The blend mode is caller-selected, as in type 04
 *
 * `solid ? 0x48 : 0x44`. Two of the ten spawners across both files let the caller choose; the
 * rest hard-code it.
 *
 * ## The seed is a rounded float draw, as in type 2e
 *
 * `(char)(int)randomFloatRange(0.0, ...)` rather than an integer draw. Three of the ten use
 * this form and the rest use `randomIntMod` or the raw RNG.
 */
void *vaPartType40SpawnMoveFrameCull_Metropolis(const float *from, const float *to,
                                                short lifetime, unsigned int color,
                                                unsigned int extra, int solid,
                                                float height, unsigned int a,
                                                unsigned int b)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x40);
    float draw;

    if (part == 0) {
        return part;
    }

    part[PART_RENDER] = 0x21;
    *(long long *)(part + 0x10) = *(long long *)&from[0];
    *(long long *)(part + 0x18) = *(long long *)&from[2];
    part[PART_BLEND] = solid ? 0x48 : 0x44;
    part[PART_FLAGS1] = 0;
    *(unsigned int *)(part + PART_COLOR) = color;
    part[PART_TEXFRAME] = g_partType40TexFrames[1];
    *(float *)(part + PART_HEIGHT) = height * WORLD_SCALE;

    draw = randomFloatRange_Metropolis(0.0f, 0.0f);
    *(short *)(part + PART_LIFETIME) = lifetime;
    part[PART_SEED] = (unsigned char)(int)draw;

    *(unsigned int *)(part + 0x38) = extra;
    *(long long *)(part + 0x20) = *(long long *)&to[0];
    *(long long *)(part + 0x28) = *(long long *)&to[2];
    *(unsigned int *)(part + 0x30) = a;
    *(unsigned int *)(part + 0x34) = b;

    return part;
}
