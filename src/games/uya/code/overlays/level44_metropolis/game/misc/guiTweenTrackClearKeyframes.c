/* shelf-compile-profile: opt_stack */
/* Subsystem: misc | Shelf: guiTweenTrackClearKeyframes */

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
void *guiTweenTrackClearKeyframes_Metropolis(void *track)
{
    unsigned int *p = (unsigned int *)((char *)track + TT_KEYFRAME);
    int n = 3;

    do {
        p[0] = 0;
        n--;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p += 4;
    } while (n != -1);

    return track;
}