/* shelf-compile-profile: opt_stack */

/* Streaming System: Stream Reader Destruction:
 * Destroys a stream reader instance and tears down its associated DMA ring buffer.
 *
 * streamReaderDestroy_Metropolis:
 *   Calls streamDmaRingDestroy on the embedded DMA ring buffer at offset +0x48,
 *   then invokes the cleanup thunk func_143280 on the reader instance.
 *   Returns 1 (success).
 */

void streamDmaRingDestroy_Metropolis(void *ring);
void func_143280(void *reader);

int streamReaderDestroy_Metropolis(void *reader);

int streamReaderDestroy_Metropolis(void *reader) {
    streamDmaRingDestroy_Metropolis((char *)reader + 0x48);
    func_143280(reader);
    return 1;
}
