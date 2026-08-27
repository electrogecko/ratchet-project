/* Recovered direct-call camera target-ownership release (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern unsigned char g_playerCameraBlocks[];   /* 0x24a040, stride 0x460 */

#define PCB_STRIDE         0x0460   /* 1120 */
#define PCB_ACTIVE_CONTEXT 0x0050
#define CONTEXT_MODE       0x0086   /* short */
#define CONTEXT_STATE      0x0070
#define CAMERA_TARGET_OWNER 0x0260

#define MOBY_PLAYER_INDEX  0x0094

/* metropolisRecoveredDirectCall_0042ec80  80 bytes / 20 instructions
 * proposed : cameraReleaseTargetOwnership  == metropolisRecoveredDirectCall_0042ec80 0x42ec80
 * evidence : sole caller `cameraAdvanceTargetModeState`; it clears the camera state's owner slot
 *            only when the caller's object currently holds it.
 * contract : (void *owner) -> int   (-1 blocked, 0 not the owner, 1 released)
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0x260` is unnamed elsewhere; "owner" is from the comparison against the argument
 *
 * ## THREE-VALUED RETURN, AND `0` MEANS "NOT YOURS" RATHER THAN FAILURE
 *
 *     -1  an external camera mode is set -- nothing was attempted
 *      0  the slot is held by somebody else -- nothing was changed
 *      1  the slot was held by this object and has been cleared
 *
 * A caller writing `if (release(m))` treats **both** -1 and 1 as success and only 0 as failure,
 * which inverts the blocked case. Only an explicit three-way test is correct. This is the second
 * tier entry with a `-1`/`0`/positive convention after `packageSection0ReadStatusCode`
 * (batch 8), and both are easy to misread as booleans.
 *
 * ## THE CLEAR LIVES IN A BRANCH-LIKELY ANNULLED SLOT
 *
 *     beql $2,$5,0x42ecc8
 *       sw $0,608($3)        ; state[+0x260] = 0 -- ONLY when the owner matches
 *
 * The store executes only when the branch is taken. The whole side effect of the function is in
 * that slot, exactly as in `effect109dClearSiblingMoby98IfVectorActive` (Task 13 batch 113). Write
 * it as the body of the `if`; a byte-exact attempt needs GCC to fill the slot, which means the
 * store must be the sole statement of the branch.
 *
 * The preceding `beqzl` does the same trick with a *load*: `lw $3,112($3)` fetches the camera
 * state only on the path that needs it.
 *
 * ## `moby[+0x94]` IS READ AS A WORD HERE AND WRITTEN AS A BYTE ELSEWHERE
 *
 * `lw $3,148($5)` takes the player index as 32 bits. `rocketTubeReleaseSlot` (batch 13) writes the
 * same offset with `sb`. Either the field is a byte with three bytes of padding that this read
 * relies on being zero, or the two functions disagree about its width. **Unresolved** -- recorded
 * rather than reconciled, and worth watching for a third sighting.
 *
 * ## The camera-block preamble again
 *
 * `mult` against a register-held 1120, then `+0x50` for the active context and `+0x86` for its
 * mode -- the same shape as batches 1 and 11. Note this one gates on the mode as "do nothing",
 * unlike `cameraEnsureAuxContextEffect` (batch 4) which branches on it. The field's meaning still
 * depends on the consumer.
 */
int cameraReleaseTargetOwnership_Metropolis(void *owner)
{
    unsigned char *m = (unsigned char *)owner;
    unsigned char *block = g_playerCameraBlocks
                         + *(int *)(m + MOBY_PLAYER_INDEX) * PCB_STRIDE;
    unsigned char *context = *(unsigned char **)(block + PCB_ACTIVE_CONTEXT);
    unsigned char *state;

    if (*(short *)(context + CONTEXT_MODE) != 0) {
        return -1;
    }
    state = *(unsigned char **)(context + CONTEXT_STATE);
    if (*(void **)(state + CAMERA_TARGET_OWNER) != owner) {
        return 0;
    }
    *(void **)(state + CAMERA_TARGET_OWNER) = 0;
    return 1;
}
