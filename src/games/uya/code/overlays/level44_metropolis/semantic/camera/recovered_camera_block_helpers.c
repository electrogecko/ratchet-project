/* Recovered direct-call helpers over the per-player camera block (Task 16, unnamed recovered-call
 * tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void cameraUpdateForwardProjectionFromTarget_Metropolis(void *context, float angle); /* 0x42f3c0 */

extern unsigned char g_playerCameraBlocks[];   /* 0x24a040, stride 0x460 */

#define PCB_STRIDE            0x0460   /* 1120 */
#define PCB_ACTIVE_CONTEXT    0x0050
#define PCB_AUX_CONTEXT       0x0124

#define CONTEXT_STATE         0x0070
#define CONTEXT_MODE          0x0086   /* short; zero means "take the request" */

#define CAMERA_MODE_REQUEST   0x0258
#define CAMERA_FWD_TARGET     0x01F4

#define MOBY_CLASS            0x0024
#define MOBY_COLLDATA         0x0098
#define CLASS_COLLDATA_SEED   0x0010

/* ## THE SHARED IDIOM OF THIS GROUP
 *
 * All three open with the same four instructions:
 *
 *     addiu $3,$0,1120
 *     lui   $2,0x25
 *     mult  $4,$4,$3
 *     addiu $2,$2,-24512      ; 0x24a040
 *     addu  $4,$4,$2
 *
 * -- `g_playerCameraBlocks + playerIndex * 0x460`, the block the `camera` cluster already
 * established. Note the index is scaled with a real `mult`, not a shift-and-add: 1120 is
 * 0x460, and GCC chose the multiplier rather than decomposing it. Reproduce the `mult`.
 *
 * Two of the three then gate on `context->CONTEXT_MODE != 0` and **return without doing
 * anything**, so an externally-driven camera mode suppresses them entirely. The gate is a signed
 * halfword load compared against zero, and the branch is the plain `bnez` -- its delay slot is
 * doing useful work in both cases, so the gate cannot be hoisted.
 */

/* metropolisRecoveredDirectCall_0042f090  52 bytes / 13 instructions
 * proposed : cameraStoreModeRequestDuration  == metropolisRecoveredDirectCall_0042f090 0x42f090
 * evidence : sole caller is `cameraUpdateModeRequestState`, which already declares it
 *            `(int playerIndex, int duration)` and passes the literal 20; the value lands in the
 *            camera state at `+0x258` behind the external-mode gate.
 * contract : (int playerIndex, int duration) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : "duration" is the caller's word, carried not confirmed -- nothing here shows the
 *            unit. What is certain is that it is a plain word store behind the mode gate.
 *
 * ## THE CALLER'S DECLARED SIGNATURE IS CORRECT HERE
 *
 * `camera/mode_request_state.c` declares this as `(int playerIndex, int duration)` and the
 * assembly agrees: `$4` is scaled by the block stride and `$5` is stored unmodified. Contrast
 * `0042f458` below, where the same file's guess does not survive contact with the disassembly.
 *
 * ## The store is unreachable whenever an external camera mode is set
 *
 * `context->CONTEXT_MODE != 0` returns immediately. So a caller that sets a mode and then
 * requests a duration in the same frame gets the duration silently dropped -- ordering matters
 * and nothing here reports the failure.
 */
void cameraStoreModeRequestDuration_Metropolis(int playerIndex, int duration)
{
    unsigned char *block = g_playerCameraBlocks + playerIndex * PCB_STRIDE;
    unsigned char *context = *(unsigned char **)(block + PCB_ACTIVE_CONTEXT);

    if (*(short *)(context + CONTEXT_MODE) != 0) {
        return;
    }
    *(int *)(*(unsigned char **)(context + CONTEXT_STATE) + CAMERA_MODE_REQUEST) = duration;
}

/* metropolisRecoveredDirectCall_0042f458  72 bytes / 18 instructions
 * proposed : cameraSetForwardProjectionTarget  == metropolisRecoveredDirectCall_0042f458 0x42f458
 * evidence : stores its first float into the camera state at `+0x1f4` and forwards its second to
 *            `cameraUpdateForwardProjectionFromTarget` (0x42f3c0), behind the same mode gate.
 * contract : (int playerIndex, float target, float angle) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : which of the two floats is "target" and which is "angle" rests on the callee's name
 *            at 0x42f3c0, which I have not read.
 *
 * ## THE CALLER'S DECLARED SIGNATURE IS WRONG -- `$5` IS NEVER READ
 *
 * `camera/mode_request_state.c` declares:
 *
 *     extern void metropolisRecoveredDirectCall_0042f458(
 *         int playerIndex, const Vec4 *target, float angle, float extra);
 *
 * There is no `Vec4 *` parameter. **`$5` is never touched by this function.** The call site does
 * set `$5` (`lw $5,324($16)` then `addiu $5,$5,16`) but that is marshalling for a *later* call in
 * the same basic block, not an argument to this one -- a register set up early and read by
 * somebody else, which is exactly the trap the caller-first rule exists to catch. Read the
 * callee's uses, not the caller's setup.
 *
 * The real shape is two floats and an index. Correct the extern in
 * `camera/mode_request_state.c` when that file is next touched; I have not edited it here
 * because it belongs to Task 13 and this is Task 16.
 *
 * ## The second float is shifted down in a delay slot that runs on both paths
 *
 *     bnez $2,0x42f494        ; mode set -> return
 *       mov.s $f12,$f13       ; delay slot: $f12 = angle
 *
 * The shift lands whether or not the branch is taken; it only matters on the fall-through, where
 * `$f12` becomes the argument to the forwarded call. `$f0` holds the first float from entry
 * (`mov.s $f0,$f12` before the block address is even computed) precisely because `$f12` is about
 * to be overwritten.
 *
 * ## The store happens in the forwarded call's delay slot
 *
 *     jal cameraUpdateForwardProjectionFromTarget
 *       swc1 $f0,500($2)      ; state[+0x1f4] = target
 *
 * So the target is written as the call is issued, and the callee can already see it. The callee
 * receives `$4` = the **active context pointer**, not the player index -- the index was consumed
 * to find the block and never survives.
 */
void cameraSetForwardProjectionTarget_Metropolis(int playerIndex, float target, float angle)
{
    unsigned char *block = g_playerCameraBlocks + playerIndex * PCB_STRIDE;
    unsigned char *context = *(unsigned char **)(block + PCB_ACTIVE_CONTEXT);

    if (*(short *)(context + CONTEXT_MODE) != 0) {
        return;
    }
    *(float *)(*(unsigned char **)(context + CONTEXT_STATE) + CAMERA_FWD_TARGET) = target;
    cameraUpdateForwardProjectionFromTarget_Metropolis(context, angle);
}

/* metropolisRecoveredDirectCall_0043a450  52 bytes / 13 instructions
 * proposed : cameraResetAuxContextMobyCollData  == metropolisRecoveredDirectCall_0043a450 0x43a450
 * evidence : reads the block's **aux** context (`+0x124`, the offset the camera cluster already
 *            names `PCB_AUX_CONTEXT`) and reseeds that moby's `collData` from its class -- the
 *            exact three-instruction shape corrected into `playerUpdateLocalFrame` in batch 105.
 * contract : (int playerIndex) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the aux context is treated as a `Moby *` because `+0x24` -> `+0x10` -> `+0x98` only
 *            makes sense for one; no call site proves the type.
 *
 * ## IT IS THE BATCH-105 SHAPE, VERBATIM
 *
 *     lw $2,36($4)        ; moby->class
 *     lw $3,16($2)        ; class->+0x10
 *     sw $3,152($4)       ; moby->collData = that
 *
 * This is the same sequence whose fabricated replacement was the worst error in Task 13 --
 * `playerUpdateLocalFrame`'s tail, corrected in batch 105. `+0x24` is the moby's class pointer,
 * `class + 0x10` holds the default collision data, and `+0x98` is `collData` (named in effect
 * batches 113-114). Seeing it a second time, in an unrelated cluster, is what promotes it from a
 * local reading to a confirmed idiom: **restore a moby's collision data from its class default.**
 *
 * ## It uses the aux context, and does not gate on the camera mode
 *
 * Unlike its two siblings above, this one reads `+0x124` rather than `+0x50` and has **no
 * `CONTEXT_MODE` gate** -- only a null check on the context itself. So it runs even while an
 * external camera mode is driving. Do not assume the gate is a property of the block.
 *
 * ## The null check's delay slot is empty
 *
 * `beqz $4,0x43a47c` is followed by a bare `nop`, which is unusual in this overlay and means GCC
 * found nothing to hoist -- the three loads all depend on `$4` being non-null. Emit the `nop`.
 *
 * Its sole caller `playerUpdatePostAnimationMovement` passes a **byte** (`lbu $4,9417($18)`) as
 * the index, so the block index is stored narrow in the player struct.
 */
void cameraResetAuxContextMobyCollData_Metropolis(int playerIndex)
{
    unsigned char *block = g_playerCameraBlocks + playerIndex * PCB_STRIDE;
    unsigned char *moby = *(unsigned char **)(block + PCB_AUX_CONTEXT);

    if (moby == 0) {
        return;
    }
    *(int *)(moby + MOBY_COLLDATA) =
        *(int *)(*(unsigned char **)(moby + MOBY_CLASS) + CLASS_COLLDATA_SEED);
}
