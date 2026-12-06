/* Recovered direct-call camera target-ownership acquisition (Task 16, unnamed recovered-call
 * tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern unsigned char g_playerCameraBlocks[];   /* 0x24a040, stride 0x460 */
extern unsigned char *g_priorityRecords;       /* 0x247ed0 -- pointer to 32-byte records */

#define PCB_STRIDE          0x0460   /* 1120 */
#define PCB_ACTIVE_CONTEXT  0x0050
#define CONTEXT_MODE        0x0086   /* short */
#define CONTEXT_STATE       0x0070
#define CAMERA_TARGET_OWNER 0x0260

#define MOBY_PLAYER_INDEX   0x0094
#define MOBY_PRIORITY_IDX   0x0084   /* short */

#define PR_STRIDE           32
#define PR_POINTER          0x001C
#define PR_LEVEL            0x001C   /* byte, inside the pointed-at record */

/* metropolisRecoveredDirectCall_0042ecd0  164 bytes / 41 instructions
 * proposed : cameraTryAcquireTargetOwnership  == metropolisRecoveredDirectCall_0042ecd0 0x42ecd0
 * evidence : sole caller `cameraAdvanceTargetModeState`; it is the exact counterpart of
 *            `cameraReleaseTargetOwnership` (`0x42ec80`, batch 14) -- same block walk, same
 *            `+0x260` slot, same three-valued return -- but it claims instead of clearing.
 * contract : (void *claimant) -> int   (-1 blocked, 0 lost to a higher priority, 1 held)
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two-level priority lookup is structural; `0x247ed0` is unnamed elsewhere
 *
 * ## THE ACQUIRE/RELEASE PAIR, 80 BYTES APART
 *
 * `0x42ec80` releases and `0x42ecd0` acquires. Both take the claimant, both index
 * `g_playerCameraBlocks` by `claimant[+0x94]`, both gate on `CONTEXT_MODE`, both operate on
 * `state[+0x260]`, and both return `-1`/`0`/`1`. Finding one gives the other -- the third
 * confirmation of the batch-6 neighbour-sweep rule after the `+0xbe` flag pair and the shield
 * timer pair.
 *
 * The return conventions line up but do **not** mean the same thing:
 *
 * |     | acquire (`0x42ecd0`) | release (`0x42ec80`) |
 * |---|---|---|
 * | `-1` | external mode -- nothing attempted | external mode -- nothing attempted |
 * | ` 0` | **lost** to a higher-priority owner | not the owner, nothing changed |
 * | ` 1` | now held (claimed, or already ours) | released |
 *
 * So `0` is "failure" for acquire and "no-op" for release. A caller sharing one truth test across
 * both is wrong for at least one of them.
 *
 * ## PRIORITY IS A TWO-LEVEL LOOKUP, AND THE COMPARISON IS UNSIGNED
 *
 *     record  = g_priorityRecords + claimant[+0x84] * 32;
 *     level   = ((unsigned char *)*(void **)(record + 0x1c))[0x1c];
 *
 * `claimant[+0x84]` is a **signed halfword** index, scaled by 32, into a table reached through a
 * pointer at `0x247ed0`; each record holds a pointer at `+0x1c`, and the priority is a **byte** at
 * `+0x1c` of *that*. Two indirections and three different `+0x1c` offsets in one expression --
 * easy to collapse by mistake into a single dereference.
 *
 * The comparison is `sltu`: **unsigned**. Ownership transfers only when
 * `ownerLevel < claimantLevel`, so equal priorities keep the incumbent and a byte of `0xff`
 * outranks everything. Using a signed compare inverts the outcome for any level above 127.
 *
 * ## Three of the four exits set their return value in a delay slot
 *
 * `-1` rides the `beqzl` mode check, the "already ours" `1` rides a `bnel`, and the successful
 * steal stores `state[+0x260] = claimant` in the `bnezl` annulled slot before falling into a
 * `jr`/`addiu $2,$0,1` pair. Only the "no current owner" path writes its store and its `1` in the
 * open. Four exits, four different schedules.
 */
int cameraTryAcquireTargetOwnership_Metropolis(void *claimant)
{
    unsigned char *m = (unsigned char *)claimant;
    unsigned char *block = g_playerCameraBlocks
                         + *(int *)(m + MOBY_PLAYER_INDEX) * PCB_STRIDE;
    unsigned char *context = *(unsigned char **)(block + PCB_ACTIVE_CONTEXT);
    unsigned char *state;
    unsigned char *owner;
    unsigned char ownerLevel;
    unsigned char claimantLevel;

    if (*(short *)(context + CONTEXT_MODE) != 0) {
        return -1;
    }
    state = *(unsigned char **)(context + CONTEXT_STATE);

    owner = *(unsigned char **)(state + CAMERA_TARGET_OWNER);
    if (owner == 0) {
        *(void **)(state + CAMERA_TARGET_OWNER) = claimant;
        return 1;
    }
    if (owner == m) {
        return 1;
    }

    ownerLevel = *(*(unsigned char **)(g_priorityRecords
                    + *(short *)(owner + MOBY_PRIORITY_IDX) * PR_STRIDE + PR_POINTER)
                  + PR_LEVEL);
    claimantLevel = *(*(unsigned char **)(g_priorityRecords
                       + *(short *)(m + MOBY_PRIORITY_IDX) * PR_STRIDE + PR_POINTER)
                     + PR_LEVEL);

    if (ownerLevel < claimantLevel) {
        *(void **)(state + CAMERA_TARGET_OWNER) = claimant;
        return 1;
    }
    return 0;
}
