/* Scanner-blind stream forwarding leaves (Task 13, semantic reconstruction -- not linked). */

extern void streamYieldThreadPrimitive_Metropolis(int ticks); /* 0x126110 */
extern int streamDmaRingGetProducedByteCount_Metropolis(void *ring);
extern void streamDmaRingGetWriteSpans_Metropolis(
    void *ring, void **ptr0, int *size0, void **ptr1, int *size1);
extern void streamDmaRingProduceBytes_Metropolis(void *ring, int bytes);
extern void streamRegisterRuntimeCallbackPrimitive_Metropolis(void); /* 0x1474d0 */
extern void streamScratchDestroyPrimitive_Metropolis(void *scratch); /* 0x194e30 */

/* streamCopyYieldThread_Metropolis  7 instructions
 * contract : () -> yield one scheduler tick
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void streamCopyYieldThread_Metropolis(void)
{
    streamYieldThreadPrimitive_Metropolis(1);
}

/* streamReaderGetProducedByteCount_Metropolis  7 instructions
 * contract : (reader) -> produced bytes from embedded ring at +0x48
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int streamReaderGetProducedByteCount_Metropolis(void *reader)
{
    return streamDmaRingGetProducedByteCount_Metropolis(
        (unsigned char *)reader + 0x48);
}

/* streamReaderGetWriteSpans_Metropolis  7 instructions
 * contract : forwards five outputs to embedded ring at reader +0x48
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void streamReaderGetWriteSpans_Metropolis(
    void *reader, void **ptr0, int *size0, void **ptr1, int *size1)
{
    streamDmaRingGetWriteSpans_Metropolis(
        (unsigned char *)reader + 0x48, ptr0, size0, ptr1, size1);
}

/* streamReaderProduceBytes_Metropolis  7 instructions
 * contract : (reader, bytes) -> publish bytes to embedded ring at +0x48
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void streamReaderProduceBytes_Metropolis(void *reader, int bytes)
{
    streamDmaRingProduceBytes_Metropolis(
        (unsigned char *)reader + 0x48, bytes);
}

/* streamReaderRegisterCallback_Metropolis  8 instructions
 * contract : () -> register callback primitive, return true
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int streamReaderRegisterCallback_Metropolis(void)
{
    streamRegisterRuntimeCallbackPrimitive_Metropolis();
    return 1;
}

/* streamScratchDestroy_Metropolis  8 instructions
 * contract : (scratch) -> destroy scratch state, return true
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int streamScratchDestroy_Metropolis(void *scratch)
{
    streamScratchDestroyPrimitive_Metropolis(scratch);
    return 1;
}
