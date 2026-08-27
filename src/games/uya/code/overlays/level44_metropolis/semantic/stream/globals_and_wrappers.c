/* Stream global state and thin wrappers -- semantic reconstruction (Task 13).
 *
 * SEMANTIC, NOT BYTE-EXACT. Not linked. See .agents/tasks/13_semantic_reconstruction.md.
 *
 * The stream subsystem keeps several singletons in overlay globals around
 * 0x249290, reached as (0x250000 - offset). Small functions read or set them and
 * forward to the real implementations.
 *
 * ONE NEIGHBOUR IS DELIBERATELY ABSENT despite looking small and safe:
 *
 *   streamCopyDmaCallback (15 instructions) contains `sync` and `ei`. It is an
 *   interrupt handler: `ei` re-enables interrupts and has no C expression at all,
 *   and the `sync` is a memory barrier whose position is load bearing. A C body
 *   would silently drop both.
 *
 * streamCopyEnableCallbacks is now reconstructed in copy_lifecycle.c, where its
 * cross-callback wait flag is explicitly volatile and its delay-slot read is preserved.
 */

extern void *g_streamScratchSingleton;   /* 0x249290 */
extern int   g_streamCopyCallbacksOn;    /* 0x2492a8 */
extern int   g_streamCopyPending;        /* 0x2492b0 */
extern int   g_streamDiscReadFlag;       /* 0x1da058, $gp-relative */

extern int  streamScratchPumpByMode_Metropolis(void *scratch);
extern int  streamScratchHasEnoughBuffered_Metropolis(void *scratch);

/* streamCopyDisableCallbacks  4 instructions
 * contract : () -- no arguments, no return used
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : clears only the enable flag. Its counterpart sets that flag AND
 *            clears a second global, so the pair is asymmetric; disabling does
 *            not undo everything enabling did.
 */
void streamCopyDisableCallbacks_Metropolis(void)
{
    g_streamCopyCallbacksOn = 0;
}

/* streamDiscReadStateInit  5 instructions
 * contract : (state, a1, a2) -> int, always 1
 * confidence: high -- all five instructions accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the arguments land out of order, a2 at +0x00 and a1 at +0x08, which
 *            is worth preserving rather than tidying: it says the caller's
 *            argument order does not mirror the structure's field order.
 */
int streamDiscReadStateInit_Metropolis(void *state, int a1, int a2)
{
    g_streamDiscReadFlag = 0;
    *(int *)((char *)state + 0x00) = a2;
    *(int *)((char *)state + 0x08) = a1;
    return 1;
}

/* streamScratchPump  9 instructions
 * contract : () -> forwards the return of streamScratchPumpByMode
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : supplies the scratch singleton so callers need not know it. The
 *            argument is loaded in the delay slot of nothing -- it is set up
 *            before the call and the delay slot holds a nop, so retail did not
 *            fold the load into the branch.
 */
int streamScratchPump_Metropolis(void)
{
    return streamScratchPumpByMode_Metropolis(g_streamScratchSingleton);
}

/* streamScratchReadyWrapper  9 instructions
 * contract : () -> forwards the return of streamScratchHasEnoughBuffered
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : identical shape to streamScratchPump against a different callee,
 *            which is what identifies g_streamScratchSingleton as one object
 *            rather than two coincidentally adjacent globals.
 */
int streamScratchReadyWrapper_Metropolis(void)
{
    return streamScratchHasEnoughBuffered_Metropolis(g_streamScratchSingleton);
}
