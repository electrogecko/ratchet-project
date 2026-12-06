/* Particle spawners for types 04, 15, 23, 3e and the two-phase type-0d updater
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaAllocPart_Metropolis(int type);
extern void vaDeletePart_Metropolis(void *part);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern int randomNext_Metropolis(void);                    /* 0x19d650 */
extern int randomIntMod_Metropolis(int modulus);
extern float randomFloatRange_Metropolis(float lo, float hi);

extern unsigned char *g_partType04TexFrame;   /* 0x292fe8 */
extern unsigned char *g_partType15TexFrame;   /* 0x29302c */
extern unsigned char *g_partType23TexFrame;   /* 0x293064 */
extern unsigned char g_partType3eTexByMode[]; /* 0x2930d0 */
extern unsigned int g_partType3eStash;        /* 0x243688 -- see the note */

#define PART_TYPE      0x00
#define PART_FLAGS1    0x01
#define PART_TEXFRAME  0x02
#define PART_BLEND     0x03
#define PART_COLOR     0x04
#define PART_SEED      0x08
#define PART_RENDER    0x09
#define PART_LIFETIME  0x0A
#define PART_HEIGHT    0x0C

/* Note on `ROUND`/`FLOOR` in the export: Ghidra emits both arms of an `in_fcsr & 3` test
 * wherever a float is converted to an integer, because it models the FPU rounding mode as
 * unknown. The EE sets it once at boot and the emitted instruction is a single `cvt.w.s`.
 * The reconstructions below use a plain cast. */

/* vaPartType15Spawn  60 instructions
 * contract : (float height, const float *from, const float *to, unsigned int color,
 *             unsigned int endColor, int lifetime, short extra) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : seven parameters recovered from register use; `$4` feeds two float-typed fields
 *            (`+0x0c` and `+0x3c`) and is therefore read as a float, but Ghidra reports it as
 *            an integer parameter
 *
 * ## THE LIFETIME IS STORED THREE TIMES IN TWO WIDTHS
 *
 * `(short)lifetime` at `+0x0a`, `(short)lifetime` again at `+0x38`, and the *height* at
 * `+0x3c`. The same three-copy shape as `vaPartType08SpawnMoveColorLerpFrame`, which keeps
 * the short for `vaFastDecTimeShort` to tick and the original for the updater's maths.
 *
 * ## The seed is a raw RNG draw truncated to a byte
 *
 * `func_0x0019d650()` returns an int and only its low byte is kept. Three spawners in this
 * file do the same, so `+0x08` is a per-particle random byte -- most likely a texture-frame
 * or phase offset, given `vaPartType65UpdateOrbitSource` advances the same field by a signed
 * step.
 *
 * ## A zero lifetime declines before allocating
 *
 * Same guard order as type 08: no slot is taken for a degenerate request.
 */
void vaPartType15Spawn_Metropolis(float height, const float *from, const float *to,
                                  unsigned int color, unsigned int endColor, int lifetime,
                                  short extra)
{
    unsigned char *part;

    if (lifetime == 0) {
        return;
    }
    part = (unsigned char *)vaAllocPart_Metropolis(0x15);
    if (part == 0) {
        return;
    }

    *(unsigned int *)(part + PART_COLOR) = color;
    part[PART_FLAGS1] = 0;
    *(float *)(part + PART_HEIGHT) = height;
    part[PART_RENDER] = 0xA4;
    part[PART_BLEND] = 0x48;
    *(long long *)(part + 0x10) = *(long long *)&from[0];
    *(long long *)(part + 0x18) = *(long long *)&from[2];

    part[PART_SEED] = (unsigned char)randomNext_Metropolis();
    *(short *)(part + PART_LIFETIME) = (short)lifetime;
    part[PART_TEXFRAME] = *g_partType15TexFrame;
    *(short *)(part + 0x3A) = extra;
    *(short *)(part + 0x38) = (short)lifetime;
    *(float *)(part + 0x3C) = height;
    *(unsigned int *)(part + 0x30) = color;
    *(unsigned int *)(part + 0x34) = endColor;
    *(long long *)(part + 0x20) = *(long long *)&to[0];
    *(long long *)(part + 0x28) = *(long long *)&to[2];
}

/* vaPartType04Spawn  64 instructions
 * contract : (const float *from, const float *to, unsigned int color,
 *             unsigned int endColor, int lifetime, short a, short b, int solid) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : same parameter-recovery caveat; `$t3` is used only as a boolean
 *
 * ## THE BLEND MODE IS PICKED BY A BOOLEAN ARGUMENT
 *
 * `blend = solid ? 0x48 : 0x44`. Every other spawner in this file hard-codes one or the
 * other -- 0x48 for types 08 and 15, 0x44 for 23 and 3e. So type 04 is the only one whose
 * caller chooses.
 *
 * ## The position quad is written twice from the same source
 *
 * `part[0x10] = *from` appears at the top and again eight statements later, with nothing
 * writing that range between them. The second store is dead and must be emitted.
 *
 * ## The lifetime is stored as a short at `+0x0a` and as a full word at `+0x3c`
 *
 * `(short)$t0` then `$t0` -- so the updater can read either the ticking counter or the
 * original span without a separate field.
 */
void vaPartType04Spawn_Metropolis(const float *from, const float *to, unsigned int color,
                                  unsigned int endColor, int lifetime, short a, short b,
                                  int solid)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(4);

    if (part == 0) {
        return;
    }

    part[PART_RENDER] = 0xA4;
    *(long long *)(part + 0x10) = *(long long *)&from[0];
    *(long long *)(part + 0x18) = *(long long *)&from[2];
    *(unsigned int *)(part + PART_COLOR) = color;
    part[PART_BLEND] = solid ? 0x48 : 0x44;
    part[PART_FLAGS1] = 0;
    part[PART_TEXFRAME] = *g_partType04TexFrame;
    part[PART_SEED] = (unsigned char)randomNext_Metropolis();
    *(int *)(part + PART_HEIGHT) = 0;

    /* dead: the same sixteen bytes were written above */
    *(long long *)(part + 0x10) = *(long long *)&from[0];
    *(long long *)(part + 0x18) = *(long long *)&from[2];

    *(short *)(part + PART_LIFETIME) = (short)lifetime;
    *(long long *)(part + 0x20) = *(long long *)&to[0];
    *(long long *)(part + 0x28) = *(long long *)&to[2];
    *(short *)(part + 0x3A) = a;
    *(int *)(part + 0x3C) = lifetime;
    *(unsigned int *)(part + 0x30) = color;
    *(unsigned int *)(part + 0x34) = endColor;
    *(short *)(part + 0x38) = b;
}

/* vaPartType3eSpawnFollowOffsetFade  62 instructions
 * contract : (const float *position, int lifetime, int mode, unsigned char flag) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT WRITES THE SHARED GLOBAL STASH AT SPAWN TIME
 *
 * `g_partType3eStash = 0x46ea6000` -- the same global `vaPartType3eUpdateFollowOffsetFade`
 * saves and restores across a mode-7 freeze. So every spawn clobbers the stash for every
 * *existing* type-3e particle, not just its own. That makes the aliasing recorded in batch 83
 * worse than a two-particle race: a spawn during a freeze resets what all of them will
 * restore.
 *
 * The value written is also the initial `+0x0c` (`0x46ea6000` = 30000.0f), so the stash is
 * seeded with a height, and the updater's restore path hands that height to whichever
 * particle runs next.
 *
 * ## THE FADE STEP IS `127 / lifetime`, ROUNDED
 *
 * Stored as a short at `+0x20`, which is exactly what the updater subtracts from the alpha
 * byte each frame. So the particle fades from full to zero over its lifetime regardless of how
 * long that is -- and a lifetime above 127 rounds the step to zero, making it immortal.
 *
 * ## The mode index is clamped to 0..1 *after* being stored unclamped
 *
 * `part[0x22] = mode` then `if (1 < mode) mode = 0;` and the clamped value indexes the
 * texture table. So the stored mode can be 2 -- which the updater treats as "follow a target"
 * -- while the texture comes from slot 0.
 *
 * ## The initial colour is `0x7f7f4040`
 *
 * Alpha 0x7f, so the fade starts at half opacity, not full, despite the step being computed
 * from 127.
 */
void *vaPartType3eSpawnFollowOffsetFade_Metropolis(const float *position, int lifetime,
                                                   int mode, unsigned char flag)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x3E);
    int texIndex;

    if (part == 0) {
        return part;
    }

    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(unsigned int *)(part + PART_HEIGHT) = 0x46EA6000;    /* 30000.0f */
    *(unsigned int *)(part + PART_COLOR) = 0x7F7F4040;
    part[PART_RENDER] = 0x44;
    part[PART_BLEND] = 0x48;
    part[PART_FLAGS1] = 0;

    g_partType3eStash = 0x46EA6000;

    part[PART_SEED] = (unsigned char)randomIntMod_Metropolis(0xFF);
    part[0x22] = (unsigned char)mode;
    part[0x23] = flag;

    texIndex = mode;
    if (texIndex > 1) {
        texIndex = 0;
    }
    *(short *)(part + PART_LIFETIME) = (short)lifetime;
    part[PART_TEXFRAME] = g_partType3eTexByMode[texIndex];
    *(short *)(part + 0x20) = (short)(int)(127.0f / (float)lifetime);

    return part;
}

/* vaPartType23SpawnGroundProbeFade  65 instructions
 * contract : (const float *position, const float *target, int mode, unsigned int extra)
 *            -> void *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : both `randomFloatRange` calls take their upper bound in `$f13`, which Ghidra
 *            leaves unattributed; the lower bounds are exact
 *
 * ## TWO RANDOM DRAWS WITH VERY DIFFERENT MAGNITUDES
 *
 * The height starts at `randomFloatRange(10500.0, ...)` and the rate at
 * `randomFloatRange(0.0029166667, ...)`. The second is about `1/343`, so the two live in the
 * same fixed-point world the projection uses (one unit is 1024) -- 10500 is roughly ten world
 * units up.
 *
 * ## Mode 2 zeroes the field it just copied
 *
 *     part[0x38] = part[0x18];
 *     if (mode == 2) part[0x38] = 0;
 *
 * The copy is emitted unconditionally and then overwritten on one path. `part[0x18]` is the z
 * of the position quad, so `+0x38` is a remembered ground height that mode 2 discards.
 *
 * ## The render byte is `0x12`, unlike every other spawner here
 *
 * Types 04, 08 and 15 use `0xa4` and 3e uses `0x44`. This one is the outlier, which with the
 * `0x80808080` half-grey colour suggests a different draw path entirely.
 */
void *vaPartType23SpawnGroundProbeFade_Metropolis(const float *position,
                                                  const float *target, int mode,
                                                  unsigned int extra)
{
    unsigned char *part = (unsigned char *)vaAllocPart_Metropolis(0x23);

    if (part == 0) {
        return part;
    }

    part[PART_FLAGS1] = 0;
    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(unsigned int *)(part + PART_COLOR) = 0x80808080;
    part[PART_RENDER] = 0x12;
    part[PART_BLEND] = 0x44;

    *(float *)(part + PART_HEIGHT) = randomFloatRange_Metropolis(10500.0f, 0.0f);
    part[PART_TEXFRAME] = *g_partType23TexFrame;
    *(long long *)(part + 0x20) = *(long long *)&target[0];
    *(long long *)(part + 0x28) = *(long long *)&target[2];
    *(unsigned int *)(part + 0x34) = extra;
    *(int *)(part + 0x30) = mode;

    *(int *)(part + 0x38) = *(int *)(part + 0x18);
    if (mode == 2) {
        *(int *)(part + 0x38) = 0;
    }
    *(float *)(part + 0x3C) = randomFloatRange_Metropolis(0.0029166667f, 0.0f);

    return part;
}

/* vaPartType0dUpdateTwoPhaseAlphaScale  75 instructions
 * contract : (unsigned char *part) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## A GENUINE TWO-PHASE ENVELOPE, WITH THE PHASE FLAG AT `+0x24`
 *
 * **Phase 0** (`+0x24 == 0`) -- rise. Alpha is `(10 - lifetime) * 9.6 + 0x20`, so over ten
 * frames it climbs from 0x20 to about 0x80. When the timer expires the phase flag is set to 1,
 * the lifetime is **reloaded with 30**, and the alpha is forced to `0x7f`.
 *
 * **Phase 1** -- fall. Alpha is `lifetime * 4.233333`, which is 127 at 30 frames and 0 at
 * zero, and the particle is deleted when the timer expires.
 *
 * So the envelope is a 10-frame ramp to half-bright, a jump to 127, then a 30-frame fade.
 * The jump is visible: the rise ends near 0x80 and phase 1 starts at 0x7f, one short.
 *
 * ## The two rate constants are chosen to land on 127, not on 128
 *
 * `9.6 * 10 = 96` above a base of 32 gives 128; `4.233333 * 30 = 127`. The rise overshoots
 * the fall's start by one, which is why the phase change writes a literal `0x7f` rather than
 * letting the formula carry over.
 *
 * ## Three per-frame integrations run before the phase test
 *
 * A byte counter at `+0x08` stepped by a signed byte at `+0x28`, a z at `+0x18` stepped by
 * `+0x30`, and a height at `+0x0c` **multiplied** by `+0x2c`. The multiply makes the scale
 * geometric while the others are linear.
 *
 * ## The colour's low 24 bits come from `+0x34` on every path
 *
 * The alpha is OR-ed into a stored base colour rather than masked into the live one, so the
 * RGB cannot drift across the phase change.
 */
void vaPartType0dUpdateTwoPhaseAlphaScale_Metropolis(unsigned char *part)
{
    unsigned int color;
    int alpha;

    part[PART_SEED] = (unsigned char)((char)part[PART_SEED] + (char)part[0x28]);
    *(float *)(part + 0x18) += *(float *)(part + 0x30);
    *(float *)(part + PART_HEIGHT) *= *(float *)(part + 0x2C);

    if (*(int *)(part + 0x24) == 0) {
        if (vaFastDecTimeShort_Metropolis((short *)(part + PART_LIFETIME)) == 0) {
            alpha = (int)((float)(10 - *(short *)(part + PART_LIFETIME)) * 9.6f);
            color = (unsigned int)((alpha + 0x20) << 24)
                    | *(unsigned int *)(part + 0x34);
        } else {
            *(int *)(part + 0x24) = 1;
            *(short *)(part + PART_LIFETIME) = 0x1E;
            color = *(unsigned int *)(part + 0x34) | 0x7F000000;
        }
    } else {
        if (vaFastDecTimeShort_Metropolis((short *)(part + PART_LIFETIME)) != 0) {
            vaDeletePart_Metropolis(part);
            return;
        }
        alpha = (int)((float)(int)*(short *)(part + PART_LIFETIME) * 4.233333f);
        color = (unsigned int)(alpha << 24) | *(unsigned int *)(part + 0x34);
    }

    *(unsigned int *)(part + PART_COLOR) = color;
}
