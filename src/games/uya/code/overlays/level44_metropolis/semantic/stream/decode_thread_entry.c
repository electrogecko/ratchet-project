/* Stream decode-thread entry sequencing (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int streamDmaRingReset_Metropolis(void *ring);                         /* 0x4cdcf0 */
extern void streamDecodeWorkQueueReset_Metropolis(void *queue);              /* 0x4cf250 */
extern int streamDecodeThreadLoop_Metropolis(void *reader);                  /* 0x4cee28 */
extern int streamReaderSetState_Metropolis(void *reader, int state);          /* 0x4cec30 */
extern unsigned char *g_streamDecodeWorkQueue_Metropolis;                    /* 0x249260 */

#define STREAM_READER_DMA_RING 0x48
#define DECODE_QUEUE_PENDING   0x0C

/* streamDecodeThreadEntry  100 bytes / 25 instructions
 * contract : (reader) -> void
 * confidence: high -- call order, drain load, back edge, and final state transition are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : queue +0x0c is named only for the nonzero-drain behavior visible here
 *
 * ## THREAD EXIT BUSY-WAITS WITHOUT A YIELD
 *
 * After resetting the embedded ring and global work queue, retail runs the decode loop once and
 * discards its result. It then repeatedly reloads queue `+0x0c` until zero, with a nop in the back
 * edge delay slot and no yield or timeout. The field is cross-thread state and must be volatile;
 * an ordinary C load could be hoisted and turn this finite drain into a permanent hang.
 */
void streamDecodeThreadEntry_Metropolis(unsigned char *reader)
{
    volatile int *pending = (volatile int *)(
        g_streamDecodeWorkQueue_Metropolis + DECODE_QUEUE_PENDING);

    streamDmaRingReset_Metropolis(reader + STREAM_READER_DMA_RING);
    streamDecodeWorkQueueReset_Metropolis(g_streamDecodeWorkQueue_Metropolis);
    streamDecodeThreadLoop_Metropolis(reader);
    while (*pending != 0) {
        /* Retail deliberately spins without yielding. */
    }
    streamReaderSetState_Metropolis(reader, 3);
}
