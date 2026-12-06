/* Recovered direct-call lifecycle for the camera block's aux context (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void *effectOClass03efCreate_Metropolis(void *cameraBlock, int playerIndex); /* 0x3be2d8 */
extern void  vaMobyDeleteFunc_Metropolis(void *moby);                               /* 0x46a7b0 */

extern unsigned char g_playerCameraBlocks[];   /* 0x24a040, stride 0x460 */

#define PCB_STRIDE          0x0460   /* 1120 */
#define PCB_AUX_CONTEXT     0x0124
#define CONTEXT_MODE        0x0086   /* short */

/* metropolisRecoveredDirectCall_0043a3b0  120 bytes / 30 instructions
 * proposed : cameraEnsureAuxContextEffect  == metropolisRecoveredDirectCall_0043a3b0 0x43a3b0
 * evidence : it creates an oclass `0x03ef` effect through `effectOClass03efCreate` and stores the
 *            result at the camera block's `+0x124`, or deletes it through `vaMobyDeleteFunc` and
 *            nulls the same field. Sole caller `cameraSelectAndUpdateActiveContext` passes a
 *            player index and a context pointer.
 * contract : (int playerIndex, unsigned char *context) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT IDENTIFIES WHAT THE "AUX CONTEXT" ACTUALLY IS
 *
 * Batch 1 reconstructed `cameraResetAuxContextMobyCollData` (`0x43a450`), which reseeds
 * `collData` on whatever lives at camera block `+0x124`, and had to declare the type as inference
 * -- "treated as a `Moby *` because `+0x24` -> `+0x10` -> `+0x98` only makes sense for one".
 *
 * This function settles it. `+0x124` holds a **moby of oclass `0x03ef`**, created here and
 * destroyed with `vaMobyDeleteFunc`. The batch-1 reading was right and is now evidence rather than
 * inference, and `PCB_AUX_CONTEXT` can be read as "the camera's owned 03ef effect".
 *
 * ## THE MODE GATE SELECTS CREATE VERSUS DESTROY, NOT WHETHER TO ACT
 *
 *     if (context->CONTEXT_MODE != 0)  -> destroy the effect if present
 *     else                             -> create it if absent
 *
 * Both siblings in batch 1 (`0042f090`, `0042f458`) treat a non-zero `CONTEXT_MODE` as "do
 * nothing". Here it is a *branch*, not a suppression. So the field is not a global "external
 * control is driving" suppressor -- it means different things to different consumers, and the
 * batch-1 note's warning not to assume the gate is a property of the block is confirmed.
 *
 * Note the mode is read from the **passed-in context**, while the effect handle lives in the
 * **block** selected by the index. Two different objects; the caller supplies both.
 *
 * ## THE BLOCK BASE IS CARRIED AS `base + 0x60` AND RECOVERED BY SUBTRACTION
 *
 *     addiu $3,$3,-24416      ; 0x24a0a0  = g_playerCameraBlocks + 0x60
 *     ...
 *     addu  $16,$6,$3         ; block + 0x60, used with +0xc4  -> block + 0x124
 *     addiu $4,$3,-96         ; 0x24a040  = the real base, recovered
 *
 * GCC held the address biased by `+0x60` so the `+0x124` accesses fit a smaller displacement, then
 * subtracted 96 to pass the true base to the create call. **The literal `0x24a040` never appears
 * as an operand.** Anyone grepping for the base address to find this function's callers will miss
 * it, and a reconstruction that keeps one un-biased pointer emits different displacements.
 *
 * ## Both early exits are branch-likely, sharing one epilogue load
 *
 * `bnezl` (effect already exists) and `beqzl` (nothing to delete) each carry
 * `ld $16,0($29)` in the annulled slot, so the restore happens only on the paths that skip the
 * work. The fall-through paths reach a second `ld $16` at `0x43a418`. Two copies of one restore,
 * the same shape as `effect109dQueueDetachChildEvent`'s two epilogue doors.
 *
 * ## The create result is stored in the branch delay slot
 *
 *     b  0x43a418
 *       sw $2,196($16)        ; block[+0x124] = the new effect
 *
 * So the handle lands as control leaves the create arm.
 */
void cameraEnsureAuxContextEffect_Metropolis(int playerIndex, unsigned char *context)
{
    unsigned char *biased = g_playerCameraBlocks + 0x60 + playerIndex * PCB_STRIDE;

    if (*(short *)(context + CONTEXT_MODE) != 0) {
        void *effect = *(void **)(biased + 0xC4);

        if (effect == 0) {
            return;
        }
        vaMobyDeleteFunc_Metropolis(effect);
        *(void **)(biased + 0xC4) = 0;
        return;
    }

    if (*(void **)(biased + 0xC4) != 0) {
        return;
    }
    *(void **)(biased + 0xC4) =
        effectOClass03efCreate_Metropolis(g_playerCameraBlocks + playerIndex * PCB_STRIDE,
                                          playerIndex);
}
