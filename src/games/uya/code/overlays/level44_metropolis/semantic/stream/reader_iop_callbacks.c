/* Stream-reader IOP callback wrappers (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void streamCopyYieldThread_Metropolis(void);                         /* 0x4cc380 */
extern void streamDmaRingPumpToIop_Metropolis(void *ring);                  /* 0x4cdf98 */
extern void streamDmaRingSnapshotIopState_Metropolis(void *ring);           /* 0x4ce180 */
extern void streamDmaRingResumeIopDma_Metropolis(void *ring);               /* 0x4ce290 */

extern unsigned char *g_streamReader_Metropolis;                            /* 0x24928c */

#define STREAM_READER_DMA_RING 0x48

/* streamReaderPumpIopDmaCallback  48 bytes / 12 instructions
 * contract : (ignored callback arguments) -> int, always 1
 * confidence: high -- all instructions and both call delay slots are accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the ownership/lifetime discipline for the mutable global reader is external
 *
 * ## THE YIELD PRECEDES THE GLOBAL READER LOAD
 *
 * Retail calls the thread-yield helper first, then executes `lui $a0,0x25` / `lw $a0,-28020`
 * and adds the embedded-ring offset in the DMA pump's call delay slot. The reader can therefore
 * change across the yield; a byte-oriented reconstruction must not cache this global beforehand.
 */
int streamReaderPumpIopDmaCallback_Metropolis(void)
{
    unsigned char *reader;

    streamCopyYieldThread_Metropolis();
    reader = g_streamReader_Metropolis;
    streamDmaRingPumpToIop_Metropolis(reader + STREAM_READER_DMA_RING);
    return 1;
}

/* streamReaderSnapshotIopCallback  40 bytes / 10 instructions
 * contract : (ignored callback arguments) -> int, always 1
 * confidence: high -- the single call and fixed return are direct from assembly
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the callback framework's unused formal parameters are intentionally omitted
 *
 * ## CALLBACK SLOT TWO SNAPSHOTS THE EMBEDDED RING
 *
 * The wrapper reloads the reader pointer at 0x24928c and passes exactly `reader + 0x48`.
 * No callback argument contributes to the operation and the callee's return is overwritten.
 */
int streamReaderSnapshotIopCallback_Metropolis(void)
{
    streamDmaRingSnapshotIopState_Metropolis(
        g_streamReader_Metropolis + STREAM_READER_DMA_RING);
    return 1;
}

/* streamReaderResumeIopDmaCallback  40 bytes / 10 instructions
 * contract : (ignored callback arguments) -> int, always 1
 * confidence: high -- the single call and fixed return are direct from assembly
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the callback framework's unused formal parameters are intentionally omitted
 *
 * ## CALLBACK SLOT THREE RESUMES THE SAME EMBEDDED RING
 *
 * This is structurally identical to the snapshot wrapper except for its callee. Retail still
 * emits a separate function and separately reloads the mutable global reader pointer.
 */
int streamReaderResumeIopDmaCallback_Metropolis(void)
{
    streamDmaRingResumeIopDma_Metropolis(
        g_streamReader_Metropolis + STREAM_READER_DMA_RING);
    return 1;
}
