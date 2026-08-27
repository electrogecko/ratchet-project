/* Recovered text-bracket widget fade and bracket-geometry update (Task 18,
 * gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define W_CH_SCALE   0x004
#define W_CH_UNK08   0x008
#define W_CH_COLOR   0x00c
#define W_IMAGE_A    0x010
#define W_IMAGE_B    0x04c
#define W_INT188     0x188   /* 392 */
#define W_INT18C     0x18c   /* 396 -- int, read back through lwc1 + cvt.s.w */
#define W_FADETICKS  0x198   /* 408 */
#define W_INT19C     0x19c   /* 412 */
#define W_INT1A0     0x1a0   /* 416 */
#define W_MODE       0x1a4   /* 420 */
#define W_FLAG190    0x190   /* 400 */
#define W_FLOAT1B0   0x1b0   /* 432 */
#define W_TEXTWIDTH  0x1b4   /* 436 */

extern float g_guiBracketOverrideA;   /* 0x245614 -- gp-11052 */
extern float g_guiBracketOverrideB;   /* 0x245618 -- gp-11048 */

extern unsigned int *guiBehaviorGetColorPtr_Metropolis(void *o);          /* 0x4c55a8 */
extern void guiAnimBehaviorSetCell2CScalar_0x4c5b90(void *o, float v);    /* 0x4c5b90 */

/* guiTextBracketWidgetUpdateFadeLayout_Metropolis  0x4c7910  620 bytes / 155 instructions
 * name     : TSV name retained.
 * contract : (void *widget) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the nine layout constants are transcribed; what the two divisors 202 and
 *            152 represent is not established. The two `$gp` overrides have no writer
 *            in this cluster.
 *
 * ## THE FADE RAMPS ARE BOTH `movz`, AND THEY CLAMP IN OPPOSITE DIRECTIONS
 *
 *     in:  addiu $17,$17,8 / slti $3,$17,129 / addiu $2,$0,128
 *          movz $17,$2,$3           ; alpha >= 129 -> 128
 *     out: addiu $17,$17,-8 / addiu $2,$0,-1 / slt $2,$2,$17
 *          movz $17,$0,$2           ; alpha <= -1 -> 0
 *
 * Both write when the compare register is **zero**, i.e. when the "in range" test
 * fails. Reading either as move-if-nonzero clamps exactly the values that were already
 * fine and leaves the out-of-range ones alone.
 *
 * The alpha source is `lbu 3($2)` -- **byte 3** of the `+0x08` channel's first word,
 * the top byte of a little-endian packed colour. It is read as a byte, ramped as an
 * `int`, and written back shifted left 24.
 *
 * ## A ZERO ALPHA CLEARS THE SCALE CHANNEL AND RETURNS
 *
 *     bnezl $17,continue
 *     lw    $3,8($18)          ; annulled when alpha is zero
 *     lw    $2,4($18)
 *     beqz  $0,return
 *     sw    $0,0($2)           ; scale cell word 0 = 0
 *
 * So a fully faded-out bracket also zeroes its own scale, and the countdown at `+408`
 * has already been decremented and stored by then.
 *
 * ## THE SAME ALPHA IS MERGED INTO FOUR SEPARATE COLOUR WORDS
 *
 * `widget->+0x08`, `widget->+0x0c`, and the colour cells of both anim sub-objects via
 * `guiBehaviorGetColorPtr`. Four `(w & 0x00ffffff) | (alpha << 24)` sequences, with
 * `0x00ffffff` built once into `$16` and the shifted alpha once into `$17`.
 *
 * ## THE MODE DISPATCH ADMITS 0 AND 1 AND REJECTS EVERYTHING ELSE, INCLUDING NEGATIVES
 *
 *     beq  $3,$4,layout        ; mode == 1
 *     slti $2,$3,2
 *     beqz $2,return           ; mode >= 2
 *     ld   $16,0($29)          ; delay slot: the epilogue begins inside the test
 *     bnez $3,return           ; mode < 2 and != 0 -> negative
 *
 * Two of the three exits carry `ld` restores in their delay slots, so the epilogue is
 * entered from three different points.
 *
 * ## THE GEOMETRY IS TWO INDEPENDENT LINEAR MAPS, EACH WITH AN OPTIONAL OVERRIDE
 *
 *     halfWidth = (textWidth >> 1) + 8                      -> +0x188
 *     rows      = ((flag190 << 4) >> 1) + 6                 -> +0x18c
 *     0x4c5b90(imageB, (halfWidth - 40.0f) / 202.0f * 0.5675f + 0.005f)
 *     if (0.0f <  overrideA) 0x4c5b90(imageB, overrideA)
 *     t         = ((float)rows - 14.0f) / 152.0f
 *     0x4c5b90(imageA, t * 0.85f + 0.03f)
 *     if (0.0f <= overrideB) 0x4c5b90(imageA, overrideB)
 *     +0x1b0    = t * 306.0f + 23.5f
 *
 * **The two override guards use different comparisons** -- `c.lt.s` for A and
 * `c.le.s` for B -- so an override of exactly `0.0f` is ignored on the first and
 * applied on the second. Both are ordered, so a NaN override is ignored by both.
 *
 * When an override fires, the computed value has **already been written** by the
 * preceding call; the override is a second call to the same setter, not a branch
 * around the first.
 *
 * `(flag190 << 4) >> 1` is `flag190 * 8` written as two shifts, and the right shift is
 * arithmetic -- so a negative `+0x190` keeps its sign. `textWidth >> 1` is likewise
 * `sra`.
 *
 * `+0x18c` is stored as an `int` and read back two instructions later with
 * `lwc1` + `cvt.s.w` -- the int-through-FPU idiom, a store/load round trip through
 * memory rather than a register conversion, exactly as in `guiTweenTrackInit`.
 *
 * ## `+0x19c` AND `+0x1a0` ARE WRITTEN WITH THE CONSTANTS 8 AND 6
 *
 * `$5` and `$6` are loaded with 8 and 6 at the top of the layout block and stored
 * thirteen and eighteen instructions later, interleaved with the float arithmetic.
 * They are the same two constants that appear as the `+8` and `+6` addends above.
 *
 * ## objdump ELIDES TWO `nop`s
 *
 * 153 listed against `620 / 4 = 155`, covering the `div.s` latency at 0x4c7a9c and
 * 0x4c7b04. One of the nine functions the pre-batch triage flagged.
 */
void guiTextBracketWidgetUpdateFadeLayout_Metropolis(void *widget)
{
    char *w = (char *)widget;
    unsigned int *cell;
    int alpha;
    int ticks;
    int halfWidth, rows;
    float t;

    cell = *(unsigned int **)(w + W_CH_UNK08);
    ticks = *(int *)(w + W_FADETICKS);
    alpha = ((unsigned char *)cell)[3];

    if (ticks > 0) {
        alpha = alpha + 8;
        if (alpha >= 129) {
            alpha = 128;              /* movz */
        }
        *(int *)(w + W_FADETICKS) = ticks - 1;
    } else {
        alpha = alpha - 8;
        if (alpha <= -1) {
            alpha = 0;                /* movz */
        }
    }

    if (alpha == 0) {
        **(unsigned int **)(w + W_CH_SCALE) = 0;
        return;
    }

    cell = *(unsigned int **)(w + W_CH_UNK08);
    *cell = (*cell & 0x00ffffffu) | ((unsigned int)alpha << 24);
    cell = *(unsigned int **)(w + W_CH_COLOR);
    *cell = (*cell & 0x00ffffffu) | ((unsigned int)alpha << 24);
    cell = guiBehaviorGetColorPtr_Metropolis(w + W_IMAGE_A);
    *cell = (*cell & 0x00ffffffu) | ((unsigned int)alpha << 24);
    cell = guiBehaviorGetColorPtr_Metropolis(w + W_IMAGE_B);
    *cell = (*cell & 0x00ffffffu) | ((unsigned int)alpha << 24);

    if (*(int *)(w + W_MODE) != 1 && *(int *)(w + W_MODE) != 0) {
        return;
    }

    halfWidth = (*(int *)(w + W_TEXTWIDTH) >> 1) + 8;
    rows = ((*(int *)(w + W_FLAG190) << 4) >> 1) + 6;
    *(int *)(w + W_INT19C) = 8;
    *(int *)(w + W_INT1A0) = 6;
    *(int *)(w + W_INT18C) = rows;
    *(int *)(w + W_INT188) = halfWidth;

    guiAnimBehaviorSetCell2CScalar_0x4c5b90(
        w + W_IMAGE_B, ((float)halfWidth - 40.0f) / 202.0f * 0.5675f + 0.005f);
    if (0.0f < g_guiBracketOverrideA) {
        guiAnimBehaviorSetCell2CScalar_0x4c5b90(w + W_IMAGE_B, g_guiBracketOverrideA);
    }

    t = ((float)*(int *)(w + W_INT18C) - 14.0f) / 152.0f;   /* reloaded from memory */
    guiAnimBehaviorSetCell2CScalar_0x4c5b90(w + W_IMAGE_A, t * 0.85f + 0.03f);
    if (0.0f <= g_guiBracketOverrideB) {                    /* `c.le.s`, not `c.lt.s` */
        guiAnimBehaviorSetCell2CScalar_0x4c5b90(w + W_IMAGE_A, g_guiBracketOverrideB);
    }

    *(float *)(w + W_FLOAT1B0) = t * 306.0f + 23.5f;
}
