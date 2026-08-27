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

/* guiTweenTrackSetKeyframeVector_Metropolis  0x4c8538  52 bytes / 13 instructions
 * name     : TSV name retained.
 * contract : (void *track, int index, float t, float x, float y, float z, float w)
 *            -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `t` is named for its destination (the per-keyframe scalar array), not
 *            from a consumer. `guiTweenTrackUpdate` (0x4c85e0) is still open.
 *
 * ## FIVE FLOAT ARGUMENTS, `$f12` THROUGH `$f16`
 *
 * And they do not go to the same place. `$f13`-`$f16` fill the 16-byte keyframe at
 * `track + 0x30 + index*16`; `$f12` alone goes to `track + 0x70 + index*4`. So the
 * first float argument is the odd one out -- a scalar in a parallel array, not the
 * `x` of the vector. Ghidra's export cannot show this; read the marshalling.
 *
 * The two index scalings are computed with two different shifts on the same value:
 *
 *     sll $2,$5,0x4 / addu $3,$4,$2      ; index*16, for the vector
 *     sll $5,$5,0x2 / addu $4,$4,$5      ; index*4,  for the scalar
 *
 * ## THE BASE IS COPIED INTO A FRESH REGISTER BEFORE EACH STORE
 *
 *     swc1 $f13,48($3)
 *     daddu $6,$3,$0 / swc1 $f14,52($6)
 *     daddu $7,$3,$0 / swc1 $f15,56($7)
 *     daddu $2,$3,$0 / swc1 $f16,60($2)
 *
 * Three copies of `$3` into `$6`, `$7` and `$2`, each used once. They are dead as
 * data flow and must be emitted anyway -- the same artefact class as the reloads in
 * `guiBehaviorSetPositionVector`, one register move further along.
 *
 * ## NO BOUNDS CHECK
 *
 * `index` is unchecked and unmasked. There are four keyframes; nothing stops a
 * fifth from writing over `TT_KEYTIME`.
 */
void guiTweenTrackSetKeyframeVector_Metropolis(void *track, int index, float t,
                                               float x, float y, float z, float w)
{
    char *kf = (char *)track + index * 16;

    *(float *)(kf + 0x30) = x;
    *(float *)(kf + 0x34) = y;
    *(float *)(kf + 0x38) = z;
    *(float *)(kf + 0x3c) = w;
    *(float *)((char *)track + index * 4 + 0x70) = t;
}

/* guiTweenTrackSetScalarPair_Metropolis  0x4c8570  24 bytes / 6 instructions
 * name     : TSV name retained.
 * contract : (void *track, int index, float a, float b) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two destinations are two parallel arrays twelve bytes apart. Which
 *            is which -- start/end, min/max, from/to -- is not established; nothing
 *            in this batch reads them.
 *
 *     sll $5,$5,0x2 / addu $2,$4,$5
 *     daddu $4,$2,$0            <- dead copy, used once
 *     swc1 $f12,0($2)           ; track + index*4 + 0x00
 *     swc1 $f13,12($4)          ; track + index*4 + 0x0c
 *
 * Twelve bytes apart at a stride of four means three elements per array, occupying
 * `+0x00..+0x17` together. `guiTweenTrackInit` only ever uses index 0. Unchecked,
 * like the keyframe setter.
 */
void guiTweenTrackSetScalarPair_Metropolis(void *track, int index, float a, float b)
{
    *(float *)((char *)track + index * 4 + TT_SCALAR_A) = a;
    *(float *)((char *)track + index * 4 + TT_SCALAR_B) = b;
}

/* guiTweenTrackStartEnabled_Metropolis  0x4c8500  28 bytes / 7 instructions
 * name     : TSV name retained.
 * contract : (void *track) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * ## IT LOADS THE PARAMETER IT IS ABOUT TO OVERWRITE, AND DISCARDS IT
 *
 *     lwc1 $f0,24($4)          <- $f0 is never read again
 *     sb   $2,40($4)
 *     jr   $31
 *     swc1 $f1,24($4)          <- overwrites the word just loaded
 *
 * A dead load of the tween parameter, immediately before storing 1.0f over it.
 * Preserve it; nothing in C emits a load whose value is unused, so a byte-exact
 * version of this function will need the load written in deliberately.
 *
 * Unlike `guiTweenTrackSetDirection` below, this one has **no guard on the started
 * flag** -- it stamps `+0x18 = 1.0f` and `+0x28 = 1` whatever the current state.
 */
void guiTweenTrackStartEnabled_Metropolis(void *track)
{
    volatile float discarded = *(float *)((char *)track + TT_PARAM);  /* dead load */

    (void)discarded;
    *((unsigned char *)track + TT_STARTED) = 1;
    *(float *)((char *)track + TT_PARAM) = 1.0f;
}

/* guiTweenTrackSetDirection_Metropolis  0x4c8590  64 bytes / 16 instructions
 * name     : TSV name retained.
 * contract : (void *track, int direction) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : "direction" is the TSV's word. The function only distinguishes `== 1`
 *            from everything else, and only to pick the parameter's starting end.
 *
 * ## THE DIRECTION IS STORED EVEN WHEN THE REST OF THE FUNCTION IS SKIPPED
 *
 *     lbu  $2,40($4)
 *     bnez $2,END
 *     sw   $5,28($4)           <- delay slot of an ORDINARY bnez
 *
 * Not `bnezl`. An already-started track still gets its direction word updated; only
 * the parameter reset and the flag store are skipped. Writing the store inside the
 * `if` body loses that, and a re-aimed running tween silently keeps its old
 * direction.
 *
 * ## THE SENSE IS INVERTED RELATIVE TO THE OBVIOUS READING
 *
 *     bne  $5,$2,L1            ; $2 == 1;  direction != 1 -> L1
 *     beqz $0,L2               ; unconditional jump
 *     sw   $0,24($4)           ; delay slot: direction == 1 -> parameter = 0
 *   L1: lui $1,0x3f80 / mtc1 $1,$f0 / swc1 $f0,24($4)   ; else parameter = 1.0f
 *
 * **Direction 1 starts the parameter at 0.0f**; anything else starts it at 1.0f.
 * `beqz $0,...` is GCC's unconditional branch, not a test worth reading as one.
 *
 * As in `guiBehaviorSetVisibleFloat`, the zero arm is an integer `sw $0` and the one
 * arm is `swc1` -- same bits, different instruction.
 */
void guiTweenTrackSetDirection_Metropolis(void *track, int direction)
{
    /* Stored unconditionally: this is the bnez's delay slot. */
    *(int *)((char *)track + TT_DIRECTION) = direction;

    if (*((unsigned char *)track + TT_STARTED) != 0) {
        return;
    }

    if (direction == 1) {
        *(unsigned int *)((char *)track + TT_PARAM) = 0u;   /* `sw $0` */
    } else {
        *(float *)((char *)track + TT_PARAM) = 1.0f;
    }
    *((unsigned char *)track + TT_STARTED) = 1;
}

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
void guiTweenTrackInit_Metropolis(void *track)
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

/* ## THE `this` RESIDUE, AND WHY TWO OF THESE RETURN `void *`
 *
 * `guiTweenTrackClearKeyframes`, `guiBehaviorHeaderInit` and `guiAnimBehaviorBaseCtor`
 * all open with `daddu $2,$4,$0` where `$4` would have served the following
 * instruction directly. That move is dead unless `$2` is the return value, and the
 * old GNU C++ ABI these overlays were built with returns `this` from constructors.
 * Declared `void *` on that evidence; no caller in the backlog consumes it yet, so
 * if one turns up that ignores it, the declaration is what changes, not the body.
 *
 * `guiTweenTrackInit` does not do this -- it moves `$4` into the callee-saved `$16`
 * because it makes three calls, and `$2` is left holding call return values.
 */
