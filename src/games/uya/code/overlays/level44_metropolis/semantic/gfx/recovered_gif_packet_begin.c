/* Recovered direct-call GIF/DMA packet header emitter (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void memCopyBlock16_Metropolis(void *dst);   /* 0x451e40 */

extern unsigned char *g_gifWriteCursor;   /* 0x249150 -- see the addressing note */

#define DMA_TAG_CNT   0x10000000u
#define GIF_NLOOP_TAG 0x6C000000u
#define GIF_REGS      0x01000404u

/* metropolisRecoveredDirectCall_004c1498  164 bytes / 41 instructions
 * proposed : gifPacketBeginList  == metropolisRecoveredDirectCall_004c1498 0x4c1498
 * evidence : sole caller `gfxBeginTerrainRenderPass`; it writes a four-word DMA/GIF header at the
 *            current write cursor and advances the cursor by `count * 16`.
 * contract : (unsigned int gifTagLow, int unused, int count) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the GIF tag fields are assembled from three literals and not decoded here; `$5` is
 *            accepted and never read
 *
 * ## THE SAME GLOBAL IS LOADED ABSOLUTELY SIX TIMES AND STORED BOTH WAYS
 *
 * `0x249150` is reached with its own `lui $N,0x25` + `lw` sequence **six separate times** -- once
 * per field written -- then stored gp-relative (`sw $2,4112($28)`, `$gp + 0x1010`) in a `jal`
 * delay slot, and finally stored absolutely again at the end.
 *
 * That is the seventh and by far the most extreme instance of the split-addressing tell in Task
 * 13/16. Six `lui`s that a single base register would have served. It is the strongest evidence
 * yet for the standing rule: **a global reached both ways, and re-materialised per access, was
 * declared as a plain extern rather than through a struct or a cached pointer.** Caching it in a
 * local will collapse six sequences into one and cannot match.
 *
 * ## THE HEADER IS FOUR WORDS AND ONLY THREE ARE COMPUTED
 *
 *     cursor[0]  = count | 0x10000000;                     /- DMA CNT tag, qwc = count -/
 *     cursor[4]  = 0;
 *     cursor[8]  = 0x01000404;
 *     cursor[12] = gifTagLow | (count << 16) | 0x6c000000;
 *
 * `count` appears twice in the header at two different scales -- as the low bits of the DMA tag
 * and shifted left 16 into the GIF tag -- and a **third** time as `count << 4`, the byte size used
 * to advance the cursor. One argument, three derived values; getting any of the three shifts wrong
 * produces a packet that is structurally valid and semantically wrong.
 *
 * ## The advance happens after a copy into the packet body
 *
 *     $4 = cursor + 16;
 *     jal memCopyBlock16($4)              /- body written by the callee -/
 *       sw $2,4112($28)                   /- cursor published gp-relative, in the delay slot -/
 *     cursor = cursor + count * 16;
 *
 * So the cursor is republished **twice**: once as `cursor + 16` before the copy (from the delay
 * slot) and once as `cursor + count*16` after it. A reader who sees only the second store will
 * think the header space was never accounted for.
 *
 * ## `$5` is a dead parameter
 *
 * The second argument register is never read. Third sighting of a caller marshalling a register
 * the callee ignores, after `0042f458` (batch 1) and `0053edc8` (batch 3) -- though here the dead
 * register is in the middle of the list rather than at the end, so the signature cannot simply be
 * shortened.
 */
void gifPacketBeginList_Metropolis(unsigned int gifTagLow, int unused, int count)
{
    int byteSize = count << 4;

    *(unsigned int *)(g_gifWriteCursor + 0) = (unsigned int)count | DMA_TAG_CNT;
    *(unsigned int *)(g_gifWriteCursor + 4) = 0;
    *(unsigned int *)(g_gifWriteCursor + 8) = GIF_REGS;
    *(unsigned int *)(g_gifWriteCursor + 12) =
        gifTagLow | ((unsigned int)count << 16) | GIF_NLOOP_TAG;

    g_gifWriteCursor = g_gifWriteCursor + 16;
    memCopyBlock16_Metropolis(g_gifWriteCursor);

    g_gifWriteCursor = g_gifWriteCursor + byteSize;
}
