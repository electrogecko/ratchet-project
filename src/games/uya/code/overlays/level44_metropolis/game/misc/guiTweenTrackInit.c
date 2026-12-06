/* shelf-compile-profile: opt_stack */
/* Subsystem: misc | Shelf: guiTweenTrackInit */

/* Recovered GUI tween-track construction and keyframe setters (Task 18,
 * gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

/* Layout recovered across the six functions in this file. Every offset below was
 * read from an `addiu`/store displacement, none inferred from a neighbour. */
#define TT_SCALAR_A   0x00   /* float[], stride 4, index-scaled */
#define TT_SCALAR_B   0x0c   /* float[], the same index, 12 bytes higher */
#define TT_PARAM      0x18   /* float -- the tween parameter, 0.0 or 1.0 at start */
#define TT_DIRECTION  0x1c   /* int */
#define TT_UNK20      0x20   /* int, zeroed by Init */
#define TT_RATE       0x24   /* float, 0.005f */
#define TT_STARTED    0x28   /* byte flag */
#define TT_UNK2C      0x2c   /* int, zeroed by Init */
#define TT_KEYFRAME   0x30   /* float[4][4] -- four 16-byte vectors, +0x30..+0x6f */
#define TT_KEYTIME    0x70   /* float[4] -- one scalar per keyframe, +0x70..+0x7f */
#define TT_UNK80      0x80   /* int, zeroed by Init */
#define TT_UNK84      0x84   /* int, set to 2 by Init */

extern void guiTweenTrackSetKeyframeVector_Metropolis(void *track, int index,
                                                      float t, float x, float y,
                                                      float z, float w); /* 0x4c8538 */
extern void guiTweenTrackSetScalarPair_Metropolis(void *track, int index,
                                                  float a, float b);     /* 0x4c8570 */

/* guiTweenTrackClearKeyframes_Metropolis  0x4c83e0  52 bytes / 13 instructions
 * name     : TSV name retained.
 * contract : (void *track) -> void *      <- see the `this` note below
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * ## FOUR ITERATIONS, AND THE LOOP COUNTS DOWN TO -1
 *
 *     addiu $5,$0,3            ; counter
 *     addiu $4,$0,-1           ; sentinel, in the ARGUMENT register
 *     L: sw $0,0($3) / addiu $5,$5,-1 / sw $0,4($3) / sw $0,8($3) / sw $0,12($3)
 *        bne $5,$4,L
 *        addiu $3,$3,16        ; delay slot
 *
 * The decrement happens between the first and second store, and the test is against
 * -1 rather than 0, so the body runs with `$5` = 3,2,1,0 -- **four** iterations,
 * clearing `+0x30 .. +0x6f`. Reading it as `while (--n)` gives three and leaves the
 * last keyframe live.
 *
 * That range is exactly the four 16-byte keyframe vectors. It stops short of the
 * per-keyframe scalars at `+0x70`, which this function does **not** clear.
 *
 * ## BOTH ARGUMENT REGISTERS ARE USED AS SCRATCH
 *
 * `$4` becomes the loop sentinel and `$5` the counter, so the function takes exactly
 * one argument despite writing to `$5`. `$2` is loaded with the incoming pointer in
 * the first instruction and never touched again -- see the `this` note.
 */

/* guiTweenTrackInit_Metropolis  0x4c8418  180 bytes / 45 instructions
 * name     : TSV name retained.
 * contract : (void *track) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0x20`, `+0x2c`, `+0x80` and `+0x84` are written here and read
 *            nowhere in this batch, so they keep placeholder names.
 *
 * ## IT MANUFACTURES 0.0f BY STORING A ZERO WORD AND READING IT BACK
 *
 *     sw   $0,24($16)          ; +0x18 = 0
 *     lwc1 $f20,24($16)        ; $f20 = the word just stored, as a float
 *
 * Not `mtc1 $0,$f20`. `$f20` then feeds all five float lanes of the first keyframe
 * call and both lanes of the scalar-pair call. The store/load round trip through
 * memory is the artefact -- it costs a load-use stall and exists because the source
 * initialised the field and then read the field, rather than using a literal.
 *
 * ## THE SAME REGISTER GOES INTO EVERY FLOAT LANE
 *
 *     mov.s $f12,$f20 / $f13 / $f14 / $f15 / $f16     ; keyframe 0 <- all zeros
 *     lui $1,0x3f80 / mtc1 $1,$f12 / mov.s ... x4     ; keyframe 1 <- all ones
 *
 * Five `mov.s` per call is what a five-float ABI looks like at a call site. It is
 * also the shape the export flattens; this is the confirmation for
 * `guiTweenTrackSetKeyframeVector`'s signature.
 *
 * ## WHAT INIT LEAVES ALONE
 *
 * | field | value |
 * |---|---|
 * | `+0x18` parameter | 0 |
 * | `+0x1c` direction | 1 |
 * | `+0x20` | 0 |
 * | `+0x24` rate | `0x3ba3d70a` = 0.005f |
 * | `+0x28` started | 0 |
 * | `+0x2c` | 0 |
 * | keyframe 0 | (0,0,0,0), scalar 0 |
 * | keyframe 1 | (1,1,1,1), scalar 1.0f |
 * | scalar pair 0 | (0.0f, 0.0f) |
 * | `+0x80` | 0 |
 * | `+0x84` | 2 |
 *
 * **Keyframes 2 and 3 are not touched, and `guiTweenTrackClearKeyframes` is not
 * called.** A freshly initialised track carries whatever was in those 32 bytes.
 * `+0x84 = 2` alongside four keyframe slots reads like a live-keyframe count, but
 * nothing in this batch consumes it.
 *
 * Direction 1 and parameter 0 agree with `guiTweenTrackSetDirection`'s mapping, and
 * the store order is worth keeping: `+0x84` is written between the second keyframe
 * call and the scalar-pair call, and `+0x20`/`+0x1c` after all three calls.
 */
void guiTweenTrackInit_Metropolis(void *track, int unused)
{
    char *t = (char *)track;
    float zero;

    *(unsigned int *)(t + TT_PARAM) = 0u;
    *(unsigned char *)(t + TT_STARTED) = 0;
    zero = *(float *)(t + TT_PARAM);          /* read back, not `mtc1 $0` */
    *(unsigned int *)(t + TT_UNK2C) = 0u;
    *(unsigned int *)(t + TT_UNK80) = 0u;
    *(float *)(t + TT_RATE) = 0.005f;

    guiTweenTrackSetKeyframeVector_Metropolis(track, 0, zero, zero, zero, zero, zero);
    guiTweenTrackSetKeyframeVector_Metropolis(track, 1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);

    *(int *)(t + TT_UNK84) = 2;
    guiTweenTrackSetScalarPair_Metropolis(track, 0, zero, zero);

    *(unsigned int *)(t + TT_UNK20) = 0u;
    *(int *)(t + TT_DIRECTION) = 1;
}