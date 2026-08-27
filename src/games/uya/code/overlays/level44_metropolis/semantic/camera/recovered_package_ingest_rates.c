/* Recovered direct-call rate setup during runtime-package ingest (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern unsigned char g_playerCameraBlocks[];   /* 0x24a040, stride 0x460 */
extern float g_playerIngestScale[];            /* 0x248050, one float per player */

#define PCB_STRIDE        0x0460   /* 1120 */
#define PCB_INVERSE_RATE  0x0128
#define PCB_RATE_TIMER    0x012C

/* metropolisRecoveredDirectCall_0043c0e8  72 bytes / 18 instructions
 * proposed : cameraSetIngestInverseRate  == metropolisRecoveredDirectCall_0043c0e8 0x43c0e8
 * evidence : sole caller `levelLoadIngestRuntimePackage`; it writes the reciprocal of its float
 *            argument into the per-player camera block and resets the adjacent word.
 * contract : (int playerIndex, float rate) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0x128`/`+0x12c` are unnamed elsewhere; `0x248050` is unnamed too, so
 *            `g_playerIngestScale` is my name
 *
 * ## IT STORES A RECIPROCAL, NOT THE ARGUMENT
 *
 *     div.s $f12,$f0,$f12        ; $f0 = 1.0f  ->  $f12 = 1.0f / rate
 *     ...
 *     swc1  $f12,296($3)         ; block[+0x128] = 1.0f / rate
 *
 * The division happens early and the result overwrites the incoming argument register, so a
 * reader skimming for `$f12` at the store sees the parameter name and misses the inversion
 * entirely. **`rate == 0` yields an infinity that is stored without check.**
 *
 * The same `1.0f` also lands unconverted in `g_playerIngestScale[playerIndex]` -- one constant,
 * two very different destinations, built once with `lui 0x3f80` + `mtc1`.
 *
 * ## THE SAME INDEX SCALES TWO STRUCTURES, AS IN BATCH 2
 *
 *     mult $3,$4,$3        ; playerIndex * 1120  -> g_playerCameraBlocks
 *     sll  $4,$4,0x2       ; playerIndex * 4     -> 0x248050
 *
 * A `mult` against a register-held 1120 for the camera block (the batch-1 idiom -- reproduce the
 * `mult`, not a shift chain) and a plain `sll` for the float array. Sharing an index does not make
 * them one structure; this is the third sighting of that pattern after `0x439670` and
 * `0x43a3b0`.
 *
 * `+0x128` and `+0x12c` sit immediately after `PCB_AUX_CONTEXT` (`+0x124`, the oclass `0x03ef`
 * effect handle identified in batch 4), so this region of the block is a small cluster of
 * per-player scalars rather than scattered fields.
 *
 * ## FOURTH `...` ELISION
 *
 * 16 instructions listed for a 72-byte body; the two missing words at `0x43c0fc`-`0x43c100` are
 * `nop`s covering the `div.s` latency. Check the count against `size / 4` -- this is now routine
 * in the tier.
 *
 * ## The timer reset is ordered before the rate store
 *
 *     sw   $0,300($3)      ; +0x12c = 0
 *     jr   $31
 *       swc1 $f12,296($3)  ; +0x128 = 1/rate, in the delay slot
 *
 * The lower offset is written **second**, from the `jr` delay slot. Writing them in address order
 * schedules differently.
 */
void cameraSetIngestInverseRate_Metropolis(int playerIndex, float rate)
{
    unsigned char *block = g_playerCameraBlocks + playerIndex * PCB_STRIDE;

    g_playerIngestScale[playerIndex] = 1.0f;
    *(int *)(block + PCB_RATE_TIMER) = 0;
    *(float *)(block + PCB_INVERSE_RATE) = 1.0f / rate;
}
