/* Recovered GUI animation pose-matrix builder (Task 18, gui/hud/matchHud cluster --
 * not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define R_JOINTCOUNT 0x04   /* signed halfword */
#define R_FRAMECOUNT 0x08   /* signed halfword */
#define R_FRAMESTRIDE 0x0a  /* signed halfword */
#define R_POSEDATA   0x20

#define J_PARENT     0x16   /* signed halfword inside each 24-byte source joint */
#define J_STRIDE     24
#define M_STRIDE     64

extern void guiDecodeJointMatrix_0x452e60(const void *src, void *dst);
extern void guiBlendJointMatrix_0x452eb8(void *dst, const void *a, const void *b,
                                         float t);
extern void guiComposeMatrixFromRows_0x452dc8(void *dst, void *row1, void *row2,
                                              void *row0);
extern void guiConcatMatrix_0x452a90(void *dst, const void *parent, const void *src);

/* guiBuildAnimPoseMatrices_Metropolis  0x4c44a8  448 bytes / 112 instructions
 * name     : TSV name retained.
 * contract : (void *resource, void *matrices, float frame) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the four callees are `va`-range matrix helpers outside this task's scope;
 *            their roles are inferred from argument shape and call order.
 *
 * ## THE NEXT FRAME WRAPS TO ZERO, VIA `movz`
 *
 *     addiu $2,$20,1           ; frame + 1
 *     lh    $3,8($19)          ; frame count
 *     slt   $3,$2,$3
 *     movz  $2,$0,$3           ; WRITES WHEN THE COMPARE IS ZERO -> next = 0
 *
 * So the blend target for the last frame is frame **0**, not a clamp to the last
 * frame. Reading `movz` the other way makes every animation freeze on its final frame
 * instead of looping.
 *
 * ## THE FRACTIONAL BLEND IS GATED ON AN EPSILON, NOT ON ZERO
 *
 *     trunc.w.s $f0,$f21 / cvt.s.w $f0,$f0
 *     sub.s  $f20,$f21,$f0
 *     lui $1,0x3a83 / ori $1,$1,0x126f   ; 0.001f
 *     c.lt.s $f1,$f20
 *     bc1f   skip
 *
 * `0.001f < fraction`, ordered -- so a NaN frame skips the blend. `trunc.w.s`, so a
 * negative frame's fraction is negative and also skips. The truncation is performed
 * **three separate times** in this function (0x4c44d0, 0x4c452c, 0x4c45b8) rather than
 * kept in a register across the two loops that clobber `$20`.
 *
 * ## THREE LOOPS, EACH RE-READING THE JOINT COUNT FROM MEMORY
 *
 *     lh $2,4($19)             ; at the bottom of every one of the three loops
 *
 * A signed halfword, reloaded per iteration, so the loops would observe a callee
 * changing it -- and the callees are matrix maths that cannot. Three loads for one
 * invariant, plus the three `blez` pre-tests.
 *
 * ## THE SOURCE AND DESTINATION STRIDES DIFFER: 24 IN, 64 OUT
 *
 * The pose data is 24 bytes per joint and the output is a 64-byte matrix per joint.
 * The frame base is `resource->+0x20 + (int)frame * resource->+0x0a`, so `+0x0a` is a
 * *byte* stride, not a joint count -- multiplying by the joint count instead lands in
 * the wrong frame for every animation whose stride is not exactly 24 per joint.
 *
 * ## THE COMPOSE LOOP WALKS THREE POINTERS SIXTEEN BYTES APART
 *
 *     addiu $18,$22,32 / addiu $17,$22,16 / daddu $16,$22,$0
 *     ... jal 0x452dc8 with ($16, $17, $18, $16)
 *     addiu $18,$18,64 / addiu $17,$17,64 / addiu $16,$16,64
 *
 * `$16` is passed **twice**, as both the first and fourth argument, so the destination
 * and one source alias. The three pointers are maintained separately rather than
 * derived from one -- three `addiu`s per iteration where one would do.
 *
 * ## THE PARENT CONCATENATION IS SKIPPED FOR NEGATIVE PARENTS, TESTED WITH `bltz`
 *
 *     lh    $5,22($20)
 *     bltz  $5,skip
 *     sll   $5,$5,0x6          ; delay slot: parent * 64, computed either way
 *
 * The shift runs even when the branch is taken, so a parent of -1 computes `-64` and
 * discards it. The joint order is not checked -- a joint whose parent index is greater
 * than its own would concatenate against a matrix that has not been composed yet.
 */
void guiBuildAnimPoseMatrices_Metropolis(void *resource, void *matrices, float frame)
{
    char *r = (char *)resource;
    char *out = (char *)matrices;
    char *src;
    int i;
    int index = (int)frame;
    float fraction;

    src = *(char **)(r + R_POSEDATA) + index * *(short *)(r + R_FRAMESTRIDE);
    for (i = 0; i < *(short *)(r + R_JOINTCOUNT); i++) {
        guiDecodeJointMatrix_0x452e60(src + i * J_STRIDE, out + i * M_STRIDE);
    }

    fraction = frame - (float)(int)frame;
    if (0.001f < fraction) {
        unsigned char temp[64];
        int next = ((int)frame + 1 < *(short *)(r + R_FRAMECOUNT))
                       ? (int)frame + 1 : 0;          /* movz: wraps to 0 */

        src = *(char **)(r + R_POSEDATA) + next * *(short *)(r + R_FRAMESTRIDE);
        for (i = 0; i < *(short *)(r + R_JOINTCOUNT); i++) {
            guiDecodeJointMatrix_0x452e60(src + i * J_STRIDE, temp);
            guiBlendJointMatrix_0x452eb8(out + i * M_STRIDE, out + i * M_STRIDE,
                                         temp, fraction);
        }
    }

    src = *(char **)(r + R_POSEDATA) + (int)frame * *(short *)(r + R_FRAMESTRIDE);
    for (i = 0; i < *(short *)(r + R_JOINTCOUNT); i++) {
        char *m = out + i * M_STRIDE;
        int parent = *(short *)(src + i * J_STRIDE + J_PARENT);

        guiComposeMatrixFromRows_0x452dc8(m, m + 16, m + 32, m);
        if (parent >= 0) {
            guiConcatMatrix_0x452a90(m, out + parent * M_STRIDE, m);
        }
    }
}
