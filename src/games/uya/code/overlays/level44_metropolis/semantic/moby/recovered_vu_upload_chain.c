/* Recovered direct-call VU upload chain walker (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void *mobyPrepareVuChainNode_Metropolis(void *node, void *ctx);   /* 0x46de18 */
extern void *mobyUploadVuChainNode_Metropolis(void *node, void *ctx);    /* 0x4406b8 */

extern unsigned char g_vuUploadRegSave[96];   /* 0x272980 -- twelve saved registers */

#define DMA_D_STAT   0x1000D000u
#define DMA_BUSY     0x0100

/* metropolisRecoveredDirectCall_00472860  224 bytes / 56 instructions
 * proposed : mobyUploadVuConstantChain  == metropolisRecoveredDirectCall_00472860 0x472860
 * evidence : sole caller `mobyRenderUploadVuConstants`; it walks a linked chain calling two
 *            per-node routines, then waits for a DMA channel to go idle.
 * confidence: medium
 * matchable: NO -- hand-written assembly, four independent tells
 * risks    : the two callee contracts are inferred from the register state at each `jal`; the
 *            chain's link is `*node` at offset zero
 *
 * ## FOUR INDEPENDENT HAND-WRITTEN TELLS -- THE CLEAREST IN THE TIER
 *
 * 1. **Twelve callee-saved registers are dumped to a fixed global**, not to the stack:
 *    `$16`-`$23`, **`$28` (`$gp`), `$29` (`$sp`), `$30` (`$fp`)** and `$31`, written to
 *    `0x272980` with `sd` and reloaded at the end. No compiler saves the stack pointer and the
 *    global pointer into a static buffer -- that is a context switch, and it makes the function
 *    non-reentrant and unsafe to interrupt.
 * 2. **`$1`/`$at` is the base pointer** for all twenty-four of those accesses. Requires
 *    `.set noat`.
 * 3. **`$f0`/`$f1` hold integers.** The two arguments are stashed with `mtc1` and recovered with
 *    `mfc1` around every call -- the FPU used as a scratch register file because the integer
 *    saved registers have just been given away. There is no floating-point arithmetic anywhere in
 *    the function.
 * 4. **`addi $4,$2,0`** -- a trapping add used as a register move where `daddu`/`move` is the
 *    compiler's form. Same tell as batches 8 and 15.
 *
 * Any one of these is decisive; together they make this unambiguous. The C below states the
 * behaviour and cannot produce these bytes.
 *
 * ## THE ARGUMENTS ARE RE-MARSHALLED FROM THE FPU ON EVERY ITERATION
 *
 *     jal  mobyPrepareVuChainNode
 *       mfc1 $5,$f1              ; ctx, recovered from the FPU
 *     mfc1 $4,$f0                ; node, recovered from the FPU
 *     jal  mobyUploadVuChainNode
 *       mfc1 $5,$f1              ; ctx again
 *
 * `$f1` is read three times per iteration and never written after entry, so the second argument is
 * loop-invariant. `$f0` is rewritten at the bottom of the loop with the next node
 * (`mtc1 $4,$f0` in the `bnez` delay slot), making the FPU the loop's induction variable.
 *
 * ## THE CHAIN LINK IS AT OFFSET ZERO AND IS TESTED BEFORE AND AFTER
 *
 *     $1 = *node;  if ($1 == 0) skip the whole loop;
 *     ... node = second call's return; $1 = *node; while ($1 != 0) ...
 *
 * The *next* pointer is the first word of each node, and the loop advances to whatever the second
 * callee returns rather than to `*node`. So the callee chooses the successor and `*node` is only
 * ever a continue/stop flag.
 *
 * ## The DMA wait is the batch-7 idiom without the `$31` trick
 *
 * A poll on `0x1000d000 & 0x100` with three elided `nop`s (objdump shows `...`; 56 instructions
 * for 224 bytes, ~53 listed). Unlike the five-member wait family of batches 7-9 this one uses an
 * **absolute** register address rather than a caller-supplied base, and it does not leave the
 * scratchpad address in `$31`.
 */
void mobyUploadVuConstantChain_Metropolis(void *node, void *ctx)
{
    if (*(void **)node != 0) {
        do {
            mobyPrepareVuChainNode_Metropolis(node, ctx);
            node = mobyUploadVuChainNode_Metropolis(node, ctx);
        } while (*(void **)node != 0);
    }

    while (*(volatile unsigned int *)DMA_D_STAT & DMA_BUSY) {
    }
}
