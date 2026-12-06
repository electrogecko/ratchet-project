/* StreamReader -- semantic reconstruction (Task 13, stream cluster).
 *
 * SEMANTIC, NOT BYTE-EXACT. Not linked. See .agents/tasks/13_semantic_reconstruction.md.
 *
 * The reader is a base object carrying a callback table, with a StreamDmaRing
 * embedded at +0x48 and a state word at +0xa8.
 *
 * The ring offset now has three independent confirmations, which is why it is
 * treated as settled:
 *   - GetProducedByteCount, ProduceBytes and GetWriteSpans (all byte-exact
 *     shelves) delegate with (char *)reader + 72
 *   - Destroy passes reader + 0x48 to streamDmaRingDestroy
 *   - Init passes reader + 0x48 to streamDmaRingInit
 *
 * The struct is still NOT size-asserted. The ring spans at least 0x58, placing
 * its end between +0xa0 and +0xa8, so whether padding separates it from `state`
 * is unresolved. Asserting a size here would bake in a guess.
 */

#include "proposed/stream.h"

extern void streamReaderBaseConstruct(void *reader);                 /* func_142728 */
extern void streamReaderSetCallback(void *reader, int slot,
                                    void *fn, int arg);              /* func_143388 */
extern void streamReaderBaseDestroy(void *reader);                   /* func_143280 */
extern int  streamReaderSourceExhausted(void *reader);               /* func_143370 */

extern void streamReaderErrorCallback_Metropolis(void);
extern void streamReaderPumpIopDmaCallback_Metropolis(void);
extern void streamReaderSnapshotIopCallback_Metropolis(void);
extern void streamReaderResumeIopDmaCallback_Metropolis(void);
extern void streamReaderPopSpanCallback_Metropolis(void);
extern void streamReaderClearState_Metropolis(void *reader);
extern int  streamReaderGetProducedByteCount_Metropolis(void *reader);
extern int  streamDmaRingInit_Metropolis(void *ring, void *buffer,
                                         unsigned int physAddr, unsigned int sectors,
                                         unsigned int a5, unsigned int a6);
extern void streamDmaRingDestroy_Metropolis(void *ring);

/* streamReaderInit  64 instructions
 * contract : (reader, a1, a2, buffer, physAddr, sectors, a5, a6) -> forwards to
 *            streamDmaRingInit; the first two arguments are consumed by the base
 *            construct and are not stored by this function directly.
 * confidence: high -- all 64 instructions accounted for. What func_142728 and
 *            func_143388 do to the object is still inferred from their arguments
 *            rather than observed, but nothing in this body is unexplained.
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none directly; it installs the DMA callbacks rather than driving DMA
 *
 * ODDITY: callbacks are registered into slots 0, 1, 2, 3 and 5. **Slot 4 is
 * skipped.** Either slot 4 has a default this reader keeps, or it is unused for
 * this object type. Recorded rather than smoothed over -- an agent reconstructing
 * func_143388's table later will want to know the gap is real and deliberate.
 */
int streamReaderInit_Metropolis(void *reader, int a1, int a2,
                                void *buffer, unsigned int physAddr,
                                unsigned int sectors, unsigned int a5,
                                unsigned int a6)
{
    streamReaderBaseConstruct(reader);

    streamReaderSetCallback(reader, 0, (void *)streamReaderErrorCallback_Metropolis, 0);
    streamReaderSetCallback(reader, 1, (void *)streamReaderPumpIopDmaCallback_Metropolis, 0);
    streamReaderSetCallback(reader, 2, (void *)streamReaderSnapshotIopCallback_Metropolis, 0);
    streamReaderSetCallback(reader, 3, (void *)streamReaderResumeIopDmaCallback_Metropolis, 0);
    streamReaderSetCallback(reader, 5, (void *)streamReaderPopSpanCallback_Metropolis, 0);

    streamReaderClearState_Metropolis(reader);

    streamDmaRingInit_Metropolis((char *)reader + 0x48, buffer, physAddr,
                                 sectors, a5, a6);
    return 1;
}

/* streamReaderDestroy  13 instructions
 * contract : (reader) -> int, always 1
 * confidence: high -- every instruction accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * note     : tears down the embedded ring before the base object, which is the
 *            reverse of Init's order and is what you would expect.
 */
int streamReaderDestroy_Metropolis(void *reader)
{
    streamDmaRingDestroy_Metropolis((char *)reader + 0x48);
    streamReaderBaseDestroy(reader);
    return 1;
}

/* streamReaderIsFinished  18 instructions
 * contract : (reader) -> int
 * confidence: high -- both exit paths and both delay slots accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : "finished" is the conjunction of two conditions -- nothing still
 *            buffered AND the source reporting exhausted. A reader with bytes
 *            outstanding is never finished even if the source is done, which is
 *            the behaviour a consumer draining the tail depends on.
 * note     : the zero return is set up in a delay slot before the branch that
 *            uses it, so the early exit yields 0 rather than the produced count.
 */
int streamReaderIsFinished_Metropolis(void *reader)
{
    if (streamReaderGetProducedByteCount_Metropolis(reader) != 0) {
        return 0;
    }
    return streamReaderSourceExhausted(reader) != 0;
}
