/* Recovered direct-call scale selection driven by obfuscated player fields (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md
 *
 * The scheme itself is documented in decomp_notes/player_cluster_progress.md. Store A:
 * counter 0x3b6fe0, body 0x3b6fe1, stride 255, modulus 510. Step 5 -> no divide layer. */
#include "uya_overlay_types.h"

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */

#define PL_MODE        0x1310
#define PL_SCALE       0x132C   /* float, the single output */
#define PL_MARKER_A    0x19E4   /* byte */
#define PL_MARKER_B    0x19E6   /* byte */
#define PL_FLAG_24FD   0x24FD   /* byte */

/* The store-A gather, emitted inline at each of the three sites. */
static unsigned int decodeStoreA(const unsigned char *field)
{
    unsigned char marker = *field;
    unsigned int address = (unsigned int)field;
    unsigned char buf[8];
    int row;
    int i;
    int k;
    unsigned int key;

    if (marker == 0) {
        return 0;
    }
    row = (int)(address - marker) & 7;
    for (i = 0, k = 0; k < 40; k += 5, i++) {
        buf[i] = g_obfStoreA[(marker + 1) + (((row + k) & 7) * 255)];
    }
    key = *(unsigned int *)&buf[0] ^ address;
    return *(unsigned int *)&buf[4] ^ key;
}

/* metropolisRecoveredDirectCall_0050a780  532 bytes / 133 instructions
 * proposed : playerSelectObfuscatedScale  == metropolisRecoveredDirectCall_0050a780 0x50a780
 * evidence : sole caller `vaSetPlayerStateFunc` -- the writer Task 15 identified for `+0x19e4`.
 *            Three inline store-A gathers select one float into `+0x132c`.
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the four scale values are unlabelled; `+0x24fd` and `+0x1310` are plain bytes/words
 *            whose meanings are not visible here
 *
 * ## IT IS THE READ SIDE OF TASK 13'S OBFUSCATION SCHEME
 *
 * Every constant matches store **A** exactly -- base `0x3b6fe0`, `body = base + marker + 1`,
 * `row = (address - marker) & 7`, **step 5** (so no divide layer), **stride 255** emitted as
 * `(x << 8) - x`, eight iterations counted as `k < 40` in steps of five, then
 * `key = buf[0..3] ^ address` and `value = buf[4..7] ^ key`.
 *
 * `(x << 8) - x` is the multiply by 255. Read as a shift-and-subtract it looks like bit
 * manipulation and the stride is lost.
 *
 * **Cross-task closure:** Task 13 derived the scheme from readers and writers in the *named*
 * clusters; Task 15 identified `vaSetPlayerStateFunc` as the writer for `+0x19e4`. That function
 * is this decoder's sole caller, so the setter decodes before it writes -- exactly the round-trip
 * rule Task 13 predicted ("inspecting a value requires a full round trip").
 *
 * ## THE SCHEME IS FIELD-GRANULAR, NOT STRUCT-GRANULAR
 *
 * `+0x19e4` and `+0x19e6` are **two bytes apart** and each is decoded with its own marker through
 * the same store A. Task 13 established the scheme is type-agnostic; this is the first sighting of
 * it on *adjacent* fields, which shows each field carries an independent marker and gather. Do not
 * assume one decode covers a neighbouring byte.
 *
 * ## `+0x19e4` IS DECODED TWICE, AGAINST TWO DIFFERENT CONSTANTS
 *
 * The first gather tests the result against **4**; if that fails the field is gathered **again**
 * from scratch and tested against **0x15**. Eight loads and an XOR chain, repeated, rather than
 * one decode compared twice.
 *
 * That is the documented cost of the scheme -- a decoded value is never cached -- and it is why
 * this function is 133 instructions for what is logically four comparisons and a float store.
 * Hoisting the decode into a local collapses two gathers into one and cannot match.
 *
 * ## FOUR SCALES, ONE OUTPUT, AND THE LAST TEST CAN OVERRIDE THE OTHERS
 *
 *     if (mode == 1)                     scale = 2.0f, return early
 *     if (v(19e4) == 4 || v2(19e4) == 0x15) {
 *         if (mode == 2)                 scale = 0.6f
 *         else                           scale = flag24fd ? 0.6f : 1.15f
 *     } else                             scale = flag24fd ? 0.6f : 1.15f
 *     if (marker(19e6) != 0 && v(19e6) == 3)  scale = 1.75f      /- overrides -/
 *
 * The `+0x19e6` test runs **after** the store and rewrites it, so 1.75f wins over everything
 * except the early return. Only `mode == 1` escapes it.
 *
 * ## The `marker == 0` short-circuit skips the gather entirely
 *
 * All three sites test the marker byte before gathering and yield zero without touching the store,
 * matching Task 13's "zero is written as the bare key" rule -- a zero field is not tamper-checked.
 */
void playerSelectObfuscatedScale_Metropolis(unsigned char *player)
{
    unsigned int v;
    float scale;

    if (*(int *)(player + PL_MODE) == 1) {
        *(float *)(player + PL_SCALE) = 2.0f;
        return;
    }

    v = decodeStoreA(player + PL_MARKER_A);
    if (v != 4) {
        v = decodeStoreA(player + PL_MARKER_A);   /* gathered again, not cached */
    }

    if ((v == 4 || v == 0x15) && *(int *)(player + PL_MODE) == 2) {
        scale = 0.6f;
    } else {
        scale = (player[PL_FLAG_24FD] != 0) ? 0.6f : 1.15f;
    }
    *(float *)(player + PL_SCALE) = scale;

    if (player[PL_MARKER_B] != 0 && decodeStoreA(player + PL_MARKER_B) == 3) {
        *(float *)(player + PL_SCALE) = 1.75f;
    }
}
