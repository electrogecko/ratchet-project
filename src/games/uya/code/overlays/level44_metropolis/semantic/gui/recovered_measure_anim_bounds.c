/* Recovered GUI animation bounding-box measurement (Task 18, gui/hud/matchHud
 * cluster -- not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define R_VERTCOUNT   0x00   /* signed halfword */
#define R_FRAMECOUNT  0x08   /* signed halfword */
#define R_SCALE       0x0c
#define R_VERTS       0x10
#define R_PACKED      0x24   /* nonzero selects the packed vertex loop */

#define SCRATCHPAD_POSES 0x70002000

extern unsigned char g_guiWideScaleFlag;   /* 0x245240 -- gp-12032 */
extern int g_screenWidth;                  /* 0x240480 */
extern int g_screenHeight;                 /* 0x240484 */
extern float g_renderProjectionScalarX;    /* 0x259a30 */
extern float g_renderProjectionScalarY;    /* 0x259a34 */

extern void memClearBlock16_Metropolis(void *dst, int bytes);            /* 0x451cb8 */
extern void guiBuildDrawStateOnStack(void *scratch);                     /* 0x4526b0 */
extern void guiBuildAnimPoseMatrices_Metropolis(void *res, void *out, float frame);
extern void guiUnpackVertex_0x452418(void *dst, unsigned long long packed);
extern void guiTransformVertex_0x4523a8(void *dst, const void *src, const void *m);
extern void guiVecMin_0x451ee8(void *dst, const void *a, const void *b);
extern void guiVecMax_0x451ed0(void *dst, const void *a, const void *b);

/* guiMeasureAnimBounds_Metropolis  0x4c46c0  848 bytes / 212 instructions
 * name     : TSV name retained.
 * contract : (void *resource, float *outWidth, float scaleX, float scaleY,
 *             float frame, float *outHeight) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : six vector helpers in the `0x45` range are outside this task's scope and
 *            are named from argument shape. The two wide-screen factors are
 *            transcribed, not derived.
 *
 * ## THIS IS THE CONSUMER `guiGetWideScaleFlag` WAS MISSING
 *
 *     lbu $2,-12032($28)       ; 0x245240
 *     beqz $2,plain
 *     ... lui $1,0x3f97 / ori $1,$1,0xa3d    ; 1.1800001f  -> X
 *     ... lui $1,0x3f90 / ori $1,$1,0x20c5   ; 1.1259999f  -> Y
 *     mul.s $f1,$f0,$f1 / mul.s $f0,$f0,$f2
 *     mul.s $f20,$f20,$f1 / mul.s $f21,$f21,$f0
 *   plain: lwc1 $f0,12($21) / mul.s $f21,$f21,$f0 / mul.s $f20,$f20,$f0
 *
 * Batch 1 left `0x245240` named only by its setter, because its two readers were still
 * open. Here it is: the flag applies **two different extra factors** to the X and Y
 * scales -- 1.18 and 1.126 -- on top of the resource's own `+0x0c`. It is not the same
 * mechanism as `g_guiWideLayoutScaleA`/`B` (1.0769 / 0.9); a second, independent
 * wide-screen correction with its own flag and its own constants.
 *
 * Both arms multiply by `+0x0c`; the wide arm folds it into the two factors first, so
 * the plain arm's two multiplies become four. All four constants have their top bit
 * clear (`lui`/`ori`).
 *
 * ## THE POSE MATRICES GO TO THE SCRATCHPAD, NOT TO A LOCAL
 *
 *     lui $5,0x7000 / ori $5,$5,0x2000
 *     jal 0x4c44a8             ; guiBuildAnimPoseMatrices(res, 0x70002000, frame)
 *
 * `0x70002000` is EE scratchpad RAM. `$23` holds it across the whole function and every
 * per-vertex transform indexes it as `0x70002000 + joint * 64`. Nothing frees or
 * guards it, so this function and anything else using the scratchpad cannot overlap.
 *
 * The build is skipped entirely when `+0x08` is zero -- and the transform loops still
 * read the scratchpad, so a zero-frame resource transforms against stale matrices.
 *
 * ## THE BASE MATRIX IS A HALF-SCREEN PERSPECTIVE DIVIDE, WITH Y NEGATED
 *
 *     sra $3,$3,0x1            ; screenH / 2   -- arithmetic, so odd heights round down
 *     div.s $f0,$f0,$f3        ; / 0x259a34
 *     neg.s $f0,$f0
 *     mul.s $f1,$f1,$f20 / mul.s $f0,$f0,$f21
 *     swc1 $f1,0($29) / swc1 $f0,36($29)
 *
 * Written to stack `+0` and `+36` of a 64-byte block that `memClearBlock16` zeroed
 * first -- so it is a matrix with only two diagonal entries set. `0x259a30` is the
 * projection scalar the `0.62f` bracket in batches 12 and 16 saves and restores, which
 * means this function's result depends on which side of that bracket it runs.
 *
 * ## TWO VERTEX LOOPS, SELECTED BY `+0x24`, DIFFERING ONLY IN THE UNPACK
 *
 *   | | `+0x24 == 0` | `+0x24 != 0` |
 *   |---|---|---|
 *   | source | `ld` an 8-byte vertex | one 32-bit packed word |
 *   | joint index | `lh 6($17)` | `packed >> 28`, **arithmetic** |
 *   | stride | 16 | 4 |
 *
 * The packed form extracts `(w << 18) >> 16` and `(w << 4) >> 16` -- fourteen-bit
 * fields left in 4-bit fixed point by the asymmetric shift pair, not shifted down to
 * integers. The joint index is `sra 28`, so the top bit makes it negative and indexes
 * backwards into the scratchpad. Both loops re-read the vertex count from `lh 0($21)`
 * every iteration.
 *
 * Otherwise the two bodies are the same four calls in the same order, written out
 * twice with different register assignments. ~30 instructions each.
 *
 * ## THE W LANE IS FORCED TO 1.0 AFTER THE UNPACK, NOT BY IT
 *
 *     jal 0x452418 ... swc1 $f20,108($29)      ; $f20 = 1.0f, set before the loop
 *
 * `$f20` holds `1.0f` for the whole loop purely to supply that one store per vertex,
 * and it is re-materialised separately in each of the two loops.
 *
 * ## THE RESULT IS IN 1/16 UNITS
 *
 *     sub.s $f1,$f1,$f3 / mul.s $f1,$f1,$f2    ; $f2 = 0x3d800000 = 0.0625f
 *
 * `(max - min) * 1/16` -- the same 4-bit fixed point the quad emitters use for screen
 * coordinates, so the output is device pixels.
 *
 * The bounds seeds are asymmetric: min starts at `(100000, 1000000)` and max at
 * `(-100000, -1000000)`. Ten times the range on Y.
 *
 * ## THE SECOND OUTPUT POINTER LIVES ON THE STACK FROM THE FIRST INSTRUCTION
 *
 *     sw $6,128($29)           ; in the delay slot of the wide-flag branch
 *     ... 210 instructions ...
 *     lw $2,128($29) / ... / swc1 $f0,0($2)
 *
 * `$6` is spilled before anything else happens and reloaded as the very last data
 * access, after every `ld` restore. This function is one of the nine the triage
 * flagged for elision -- four `nop`s, at 0x4c47ac and 0x4c47bc, covering the two
 * `div.s` latencies.
 */
void guiMeasureAnimBounds_Metropolis(void *resource, float *outWidth, float scaleX,
                                     float scaleY, float frame, float *outHeight)
{
    char *r = (char *)resource;
    unsigned char base[64];
    float bounds[8];        /* +64: min.xy, +80: max.xy in the retail frame */
    unsigned char vert[16];
    int i;

    if (g_guiWideScaleFlag != 0) {
        scaleX = scaleX * (*(float *)(r + R_SCALE) * 1.1800001f);
        scaleY = scaleY * (*(float *)(r + R_SCALE) * 1.1259999f);
    } else {
        scaleY = scaleY * *(float *)(r + R_SCALE);
        scaleX = scaleX * *(float *)(r + R_SCALE);
    }

    memClearBlock16_Metropolis(base, 64);
    *(float *)(base + 0) =
        ((float)(g_screenWidth >> 1) / g_renderProjectionScalarX) * scaleX;
    *(float *)(base + 36) =
        -((float)(g_screenHeight >> 1) / g_renderProjectionScalarY) * scaleY;
    guiBuildDrawStateOnStack(base);

    if (*(short *)(r + R_FRAMECOUNT) != 0) {
        guiBuildAnimPoseMatrices_Metropolis(resource, (void *)SCRATCHPAD_POSES, frame);
    }

    bounds[0] = 100000.0f;    bounds[1] = 1000000.0f;
    bounds[4] = -100000.0f;   bounds[5] = -1000000.0f;

    if (*(int *)(r + R_PACKED) == 0) {
        unsigned char *v = *(unsigned char **)(r + R_VERTS);

        for (i = 0; i < *(short *)(r + R_VERTCOUNT); i++) {
            guiUnpackVertex_0x452418(vert, *(unsigned long long *)v);
            *(float *)(vert + 12) = 1.0f;
            guiTransformVertex_0x4523a8(vert, vert,
                (void *)(SCRATCHPAD_POSES + (*(short *)(v + 6) << 6)));
            guiTransformVertex_0x4523a8(vert, vert, base);
            guiVecMin_0x451ee8(&bounds[0], &bounds[0], vert);
            guiVecMax_0x451ed0(&bounds[4], &bounds[4], vert);
            v += 16;
        }
    } else {
        unsigned char *v = *(unsigned char **)(r + R_VERTS);

        for (i = 0; i < *(short *)(r + R_VERTCOUNT); i++) {
            int w = *(int *)v;
            int lane[2];

            lane[0] = (w << 18) >> 16;
            lane[1] = (w << 4) >> 16;
            guiUnpackVertex_0x452418(vert, *(unsigned long long *)lane);
            *(float *)(vert + 12) = 1.0f;
            guiTransformVertex_0x4523a8(vert, vert,
                (void *)(SCRATCHPAD_POSES + ((w >> 28) << 6)));
            guiTransformVertex_0x4523a8(vert, vert, base);
            guiVecMin_0x451ee8(&bounds[0], &bounds[0], vert);
            guiVecMax_0x451ed0(&bounds[4], &bounds[4], vert);
            v += 4;
        }
    }

    *outWidth = (bounds[4] - bounds[0]) * 0.0625f;
    *outHeight = (bounds[5] - bounds[1]) * 0.0625f;
}
