/* StreamDecodeWorkQueue -- semantic reconstruction (Task 13, stream cluster).
 *
 * SEMANTIC, NOT BYTE-EXACT. Not linked into the overlay. See
 * .agents/tasks/13_semantic_reconstruction.md.
 *
 * Grouped by cohesion rather than address: these five functions define one
 * structure between them and read as a unit. Their addresses are not contiguous,
 * which unlinked files are free to ignore.
 *
 * Structure: see code/include/proposed/stream.h. Reproduced here so this file
 * reads standalone; the proposal file is the one a consolidation pass merges.
 */

/* CORRECTION (recorded, not silently applied): an earlier revision of this file
 * described +0x04 as "never touched by any of the five" functions then known.
 * That was true of those five and wrong as a claim about the field. Init,
 * GetReadyEntry and Submit all use it: it is a second array.
 *
 * The queue owns TWO parallel arrays with different strides --
 *   +0x00  data buffers,       stride 0xD0000 (851,968 bytes)
 *   +0x04  entry descriptors,  stride 0x27E40 (162,880 bytes)
 * indexed by the same slot number. Reading five functions gave a plausible and
 * incomplete structure; reading eight changed it. */

typedef struct StreamDecodeEntry {
    int state;          /* +0x00  Init clears it, Submit sets 2  */
    int index;          /* +0x04  Init writes the slot ordinal   */
} StreamDecodeEntry;

typedef struct StreamDecodeWorkQueue {
    void *dataBase;     /* +0x00  data buffer array              */
    void *entryBase;    /* +0x04  entry descriptor array         */
    int writeIndex;     /* +0x08  advanced modulo capacity       */
    int readyCount;     /* +0x0c  entries submitted, not consumed*/
    int capacity;       /* +0x10                                 */
} StreamDecodeWorkQueue;

#define STREAM_DECODE_SLOT_STRIDE  0xD0000
#define STREAM_DECODE_ENTRY_STRIDE 0x27E40

/* streamDecodeWorkQueueReset  0x4cf250, 16 B
 * contract : (queue) -- single pointer, no return used by callers
 * confidence: high -- two stores and the return, all accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * unknowns : none
 * note     : retail stores +0x0c before +0x08; ordering is not observable here.
 */
void streamDecodeWorkQueueReset_Metropolis(StreamDecodeWorkQueue *q)
{
    q->readyCount = 0;
    q->writeIndex = 0;
}

/* streamDecodeWorkQueueIsEmpty  0x4cf328, 12 B  [already byte-exact]
 * contract : (queue) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int streamDecodeWorkQueueIsEmpty_Metropolis(StreamDecodeWorkQueue *q)
{
    return q->readyCount == 0;
}

/* streamDecodeWorkQueueIsFull  0x4cf260, 20 B  [already byte-exact]
 * contract : (queue) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * note     : this is what pins +0x10 as the limit on +0x0c rather than a second
 *            independent index.
 */
int streamDecodeWorkQueueIsFull_Metropolis(StreamDecodeWorkQueue *q)
{
    return q->readyCount == q->capacity;
}

/* streamDecodeWorkQueueConsumeReady  0x4cf390, 32 B
 * contract : (queue) -- no return used
 * confidence: high -- load, guard, reload, decrement, store, return
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : retail reloads +0x0c after the branch rather than reusing the
 *            register it just tested. Semantically identical; it would matter
 *            only to a byte-exact promotion, where the reload must be preserved.
 */
void streamDecodeWorkQueueConsumeReady_Metropolis(StreamDecodeWorkQueue *q)
{
    if (q->readyCount > 0) {
        q->readyCount = q->readyCount - 1;
    }
}

/* streamDecodeWorkQueueGetFreeData  0x4cf2f0, 64 B
 * contract : (queue) -> void * -- null when the queue is full
 * confidence: high -- every instruction accounted for, including the frame,
 *            the tail call to IsFull and the multiply
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * unknowns : what a slot holds. The stride is 0xD0000 (851,968 bytes), recorded
 *            as observed; nothing here proves the content.
 */
void *streamDecodeWorkQueueGetFreeData_Metropolis(StreamDecodeWorkQueue *q)
{
    if (streamDecodeWorkQueueIsFull_Metropolis(q)) {
        return 0;
    }
    return (char *)q->dataBase + (q->writeIndex * STREAM_DECODE_SLOT_STRIDE);
}

extern void streamDecodeLockAcquire(void);   /* func_12CD60 */
extern void streamDecodeLockRelease(void);   /* func_12CDB0 */

/* streamDecodeWorkQueueInit  22 instructions
 * contract : (queue, void *dataBase, void *entryBase, int capacity)
 * confidence: high -- both stores and the whole init loop accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the loop seeds every entry with its own ordinal at +0x04 and clears
 *            its state, so an entry knows its own slot number for the lifetime
 *            of the queue. That is what lets GetReadyEntry return a bare pointer
 *            without the caller tracking an index.
 */
void streamDecodeWorkQueueInit_Metropolis(StreamDecodeWorkQueue *q, void *dataBase,
                                          void *entryBase, int capacity)
{
    int i;

    q->readyCount = 0;
    q->dataBase = dataBase;
    q->entryBase = entryBase;
    q->capacity = capacity;
    q->writeIndex = 0;

    for (i = 0; i < capacity; i++) {
        StreamDecodeEntry *e =
            (StreamDecodeEntry *)((char *)q->entryBase + i * STREAM_DECODE_ENTRY_STRIDE);
        e->state = 0;
        e->index = i;
    }
}

/* streamDecodeWorkQueueGetReadyEntry  23 instructions
 * contract : (queue) -> StreamDecodeEntry *, null when empty
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the read slot is derived, not stored --
 *            (writeIndex - readyCount + capacity) % capacity. The same identity
 *            appears in streamRingGetUsedSpan, so both structures keep a write
 *            position and a count and reconstruct the read position on demand.
 *            That is a house style here, not a coincidence.
 */
StreamDecodeEntry *streamDecodeWorkQueueGetReadyEntry_Metropolis(StreamDecodeWorkQueue *q)
{
    int readIndex;

    if (streamDecodeWorkQueueIsEmpty_Metropolis(q)) {
        return 0;
    }
    readIndex = (q->writeIndex - q->readyCount + q->capacity) % q->capacity;
    return (StreamDecodeEntry *)((char *)q->entryBase
                                 + readIndex * STREAM_DECODE_ENTRY_STRIDE);
}

/* streamDecodeWorkQueueSubmit  28 instructions
 * contract : (queue)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the body is bracketed by func_12CD60/func_12CDB0, which is the same
 *            acquire/release shape the DMA ring uses. The decode thread consumes
 *            this queue concurrently, so that bracket is load bearing and this C
 *            does not reproduce it -- see the concurrency note in dma_ring.c.
 * note     : marks the entry state 2 before advancing, so a consumer observing
 *            the count increment always sees a state already set.
 */
void streamDecodeWorkQueueSubmit_Metropolis(StreamDecodeWorkQueue *q)
{
    StreamDecodeEntry *e;

    streamDecodeLockAcquire();

    e = (StreamDecodeEntry *)((char *)q->entryBase
                              + q->writeIndex * STREAM_DECODE_ENTRY_STRIDE);
    e->state = 2;

    q->readyCount = q->readyCount + 1;
    q->writeIndex = (q->writeIndex + 1) % q->capacity;

    streamDecodeLockRelease();
}
