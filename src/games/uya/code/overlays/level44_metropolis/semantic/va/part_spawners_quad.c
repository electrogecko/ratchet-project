/* Particle spawners for types 0f and 5b -- the pair Ghidra's export cannot render
 * (Task 13, semantic reconstruction -- not linked).
 *
 * ## THESE TWO ARE THE SAME FUNCTION TWICE
 *
 * `0x48c648` and `0x4963a8` share their prologue instruction for instruction: the same nine
 * registers saved with `sq`, the same argument shuffle into `$17`-`$23`/`$30`, the same
 * lifetime guard, the same allocation-failure path. They differ in four places:
 *
 * | | type 0f | type 5b |
 * |---|---|---|
 * | part type | `0x0f` | `0x5b` |
 * | texture table | `0x293014` | `0x293144` |
 * | frame selection | always `table[0]` | `table[0]` if -1, else `table[index]` |
 * | rate at `+0x2c` | literal `0.00403` | `$f13 * 0.000277` |
 *
 * Type 5b saves a second float (`$f21 = $f13`) for that last one; type 0f does not.
 *
 * ## WHY THE EXPORT FAILS ON THEM
 *
 * The prologue saves callee-saved registers with `sq` (128-bit) rather than `sd`. Ghidra
 * models the upper 64 bits as live inputs it cannot attribute and emits forty lines of
 * `auVarN._8_8_ = in_q_sN._8_8_` before any real statement. The registers are only ever used
 * as 32-bit values; the quadword saves are the EE's normal way of preserving them.
 *
 * ## THE ARGUMENT LIST RUNS `$4`-`$11` AND THEN SPILLS TO THE STACK
 *
 * Eight integer arguments in `$a0`-`$a3` and `$t0`-`$t3`, then a **ninth read from
 * `176($29)`** -- exactly the frame size, so it is the caller's argument slot. It is loaded
 * with `lwc1` and `cvt.s.w`, i.e. passed as an integer and converted to float on arrival.
 *
 * That confirms the integer half of the ABI note carried from the player cluster, and shows
 * where the spill boundary is.
 */
#include "uya_overlay_types.h"

extern void *vaAllocPart_Metropolis(int type);
extern int randomNext_Metropolis(void);

extern unsigned char *g_partType0fTexTable;   /* *(void **)0x293014 */
extern unsigned char *g_partType5bTexTable;   /* *(void **)0x293144 */

#define PART_FLAGS1   0x01
#define PART_TEXFRAME 0x02
#define PART_BLEND    0x03
#define PART_COLOR    0x04
#define PART_SEED     0x08
#define PART_RENDER   0x09
#define PART_LIFETIME 0x0A
#define PART_HEIGHT   0x0C

/* vaPartType0fSpawnColorLerpMoveSpin  80 instructions
 * contract : (const float *position, const float *velocity, unsigned int color,
 *             unsigned int endColor, int lifetime, short spin, int texIndex,
 *             int blend, int scaleInt, float height) -> void *
 * confidence: medium-high
 * matchable: NO -- mechanical retail classes: sq-lq-callee-saved-frame; evidence: `lq` and `sq` — YES for data movement, NO for the register frame
 * risks    : ten parameters recovered from register use and the one stack slot; each
 *            destination field is exact, the declaration order is the ABI's
 *
 * ## THE SECOND HALF OF THE PARTICLE IS ADDRESSED THROUGH A `+0x20` CURSOR
 *
 * `$2 = part + 32` is computed once and then used for six stores at `+0x10`..`+0x1c` *of that
 * cursor* -- i.e. `+0x30`..`+0x3c` of the particle. Reading those offsets without noticing the
 * rebase puts every field twenty bytes early.
 *
 * ## Two `-1` sentinels, for two different fields
 *
 * `blend == -1` falls back to `0x48`, and `texIndex == -1` falls back to `table[0]`. Type 5b
 * uses its index to select a frame; **type 0f ignores it entirely** and always takes
 * `table[0]`, so its sentinel test has one live arm.
 *
 * ## The lifetime is stored twice and the height three times
 *
 * `(short)lifetime` at `+0x0a` and again at `+0x38`; `height` at `+0x0c` and `+0x3c`, with the
 * converted stack argument at `+0x1c`. The updater needs the originals after the live values
 * have moved.
 *
 * ## A zero lifetime declines before allocating
 *
 * `bnez $17` at the top, the same guard order as types 08 and 15.
 */
void *vaPartType0fSpawnColorLerpMoveSpin_Metropolis(const float *position,
                                                    const float *velocity,
                                                    unsigned int color,
                                                    unsigned int endColor, int lifetime,
                                                    short spin, int texIndex, int blend,
                                                    int scaleInt, float height)
{
    unsigned char *part;
    unsigned char *tail;

    if (lifetime == 0) {
        return 0;
    }
    part = (unsigned char *)vaAllocPart_Metropolis(0x0F);
    if (part == 0) {
        return part;
    }

    *(unsigned int *)(part + PART_COLOR) = color;
    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(float *)(part + 0x1C) = (float)scaleInt;
    part[PART_RENDER] = 0xA4;

    if (blend == -1) {
        part[PART_BLEND] = 0x48;
    } else {
        part[PART_BLEND] = (unsigned char)blend;
    }
    part[PART_FLAGS1] = 0;
    *(float *)(part + PART_HEIGHT) = height;
    part[PART_SEED] = (unsigned char)randomNext_Metropolis();

    if (texIndex == -1) {
        part[PART_TEXFRAME] = *g_partType0fTexTable;
    } else {
        part[PART_TEXFRAME] = (unsigned char)texIndex;
    }

    *(short *)(part + PART_LIFETIME) = (short)lifetime;

    tail = part + 32;
    *(short *)(tail + 0x18) = (short)lifetime;
    *(float *)(tail + 0x1C) = height;
    *(unsigned int *)(tail + 0x10) = color;
    *(unsigned int *)(tail + 0x14) = endColor;
    *(short *)(tail + 0x1A) = spin;

    *(long long *)(part + 0x20) = *(long long *)&velocity[0];
    *(long long *)(part + 0x28) = *(long long *)&velocity[2];
    *(float *)(tail + 0x0C) = 0.0040299999f;   /* 0x3b84e478 */

    return part;
}

/* vaPartType5bSpawnColorMoveFall  85 instructions
 * contract : (const float *position, const float *velocity, unsigned int color,
 *             unsigned int endColor, int lifetime, short spin, int texIndex,
 *             int blend, int scaleInt, float height, float rate) -> void *
 * confidence: medium-high
 * matchable: NO -- mechanical retail classes: sq-lq-callee-saved-frame; evidence: `lq` and `sq` — YES for data movement, NO for the register frame
 * risks    : same parameter-recovery caveat, with an eleventh argument in `$f13`
 *
 * ## IT USES ITS TEXTURE INDEX WHERE TYPE 0f DISCARDS IT
 *
 *     if (texIndex == -1) frame = table[0];
 *     else                frame = table[texIndex];
 *
 * The `else` arm reloads the table pointer rather than reusing the one the `if` arm loaded --
 * two `lw` of `12612($2)` in the same function.
 *
 * ## THE RATE IS A PRODUCT, NOT A LITERAL
 *
 * `+0x2c = $f13 * 0.00027777778` -- the same `1/3600` factor
 * `vaPartType63SpawnDampedVelocity` applies to its own drawn rate. Type 0f writes a bare
 * `0.00403` there instead, so the two particles' rate fields are not in the same units.
 *
 * ## The multiply is scheduled between two unrelated stores
 *
 * `mul.s $f0, $f21, $f0` sits between the `lq` of the velocity and the `sq` that stores it,
 * filling the load's latency.
 */
void *vaPartType5bSpawnColorMoveFall_Metropolis(const float *position,
                                                const float *velocity, unsigned int color,
                                                unsigned int endColor, int lifetime,
                                                short spin, int texIndex, int blend,
                                                int scaleInt, float height, float rate)
{
    unsigned char *part;
    unsigned char *tail;

    if (lifetime == 0) {
        return 0;
    }
    part = (unsigned char *)vaAllocPart_Metropolis(0x5B);
    if (part == 0) {
        return part;
    }

    *(unsigned int *)(part + PART_COLOR) = color;
    *(long long *)(part + 0x10) = *(long long *)&position[0];
    *(long long *)(part + 0x18) = *(long long *)&position[2];
    *(float *)(part + 0x1C) = (float)scaleInt;
    part[PART_RENDER] = 0xA4;

    if (blend == -1) {
        part[PART_BLEND] = 0x48;
    } else {
        part[PART_BLEND] = (unsigned char)blend;
    }
    part[PART_FLAGS1] = 0;
    *(float *)(part + PART_HEIGHT) = height;
    part[PART_SEED] = (unsigned char)randomNext_Metropolis();

    if (texIndex == -1) {
        part[PART_TEXFRAME] = *g_partType5bTexTable;
    } else {
        part[PART_TEXFRAME] = g_partType5bTexTable[texIndex];
    }

    *(short *)(part + PART_LIFETIME) = (short)lifetime;

    tail = part + 32;
    *(short *)(tail + 0x18) = (short)lifetime;
    *(float *)(tail + 0x1C) = height;
    *(unsigned int *)(tail + 0x10) = color;
    *(unsigned int *)(tail + 0x14) = endColor;
    *(short *)(tail + 0x1A) = spin;

    *(long long *)(part + 0x20) = *(long long *)&velocity[0];
    *(long long *)(part + 0x28) = *(long long *)&velocity[2];
    *(float *)(tail + 0x0C) = rate * 0.00027777778f;   /* 0x3991a2b4 */

    return part;
}
