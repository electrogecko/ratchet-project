/* StreamRing -- semantic reconstruction (Task 13, stream cluster).
 *
 * SEMANTIC, NOT BYTE-EXACT. Not linked. See .agents/tasks/13_semantic_reconstruction.md.
 *
 * A byte ring with its control block placed *after* the storage rather than
 * before it. Every function starts `lui $v0, 5; addu $a0, $a0, $v0`, forming
 * base+0x50000, then addresses 0x0/0x4/0x8 from there -- so the three control
 * words live at +0x50000, +0x50004 and +0x50008, and the preceding 0x50000 bytes
 * are the buffer.
 *
 * That reading is confirmed by Init, which stores 0x50000 into +0x50008: the
 * capacity it records equals the storage the layout implies. Two independent
 * facts agreeing is why this struct is stated with confidence while StreamReader
 * next door is not.
 *
 * Only a write position and a used count are kept; no read pointer. The read
 * position is derivable as (writePos - used + capacity) % capacity, which is why
 * Consume adjusts only the count.
 */

typedef struct StreamRing {
    char data[0x50000];        /* +0x00000  storage                              */
    unsigned int writePos;     /* +0x50000  offset into data, wrapped by capacity */
    unsigned int used;         /* +0x50004  bytes currently held                  */
    unsigned int capacity;     /* +0x50008  set to 0x50000 by Init                */
} StreamRing;

/* streamRingInit  0x4cd930, 24 B
 * contract : (ring)
 * confidence: high -- three stores and the return, all accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : capacity is written from the same register holding the 0x50000
 *            base adjustment, which is what ties the constant to the layout.
 */
void streamRingInit_Metropolis(StreamRing *ring)
{
    ring->capacity = 0x50000;
    ring->used = 0;
    ring->writePos = 0;
}

/* streamRingGetFreeSpan  0x4cd918, 48 B
 * contract : (ring, void **outWrite) -> int free bytes
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : *outWrite is written only when the ring is not full. A caller that
 *            ignores the return value and uses the pointer would read a stale
 *            one; retail's guard is load bearing, not an optimisation.
 */
int streamRingGetFreeSpan_Metropolis(StreamRing *ring, void **outWrite)
{
    int free = (int)(ring->capacity - ring->used);
    if (free != 0) {
        *outWrite = ring->data + ring->writePos;
    }
    return free;
}

/* streamRingProduce  0x4cd960, 60 B
 * contract : (ring, int count)
 * confidence: high -- every instruction accounted for including the movn and
 *            the div/mfhi pair
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the wrap uses a real integer division by capacity rather than a
 *            mask, so capacity need not be a power of two -- and 0x50000 is not
 *            one. A byte-exact promotion will need -mno-check-zero-division,
 *            since this GCC otherwise emits a divide-by-zero trap retail lacks.
 * note     : advances by min(count, free); it clamps rather than rejecting an
 *            oversized request.
 */
void streamRingProduce_Metropolis(StreamRing *ring, int count)
{
    unsigned int free = ring->capacity - ring->used;
    unsigned int take = ((unsigned int)count < free) ? (unsigned int)count : free;

    ring->used = ring->used + take;
    ring->writePos = (ring->writePos + take) % ring->capacity;
}

/* streamRingConsume  0x4cd990, 36 B
 * contract : (ring, int count)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : adjusts only the count, never a position -- consistent with there
 *            being no read pointer in the structure.
 */
void streamRingConsume_Metropolis(StreamRing *ring, int count)
{
    unsigned int used = ring->used;
    unsigned int drop = ((unsigned int)count < used) ? (unsigned int)count : used;

    ring->used = used - drop;
}

/* streamRingGetUsedSpan  0x4cd9a0, 64 B
 * contract : (ring, void **outRead) -> int bytes available to read
 * confidence: high -- both paths and both delay slots accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the wrap is a real division, as in Produce
 * note     : this CONFIRMS the read position is derived rather than stored.
 *            The reconstruction of streamRingConsume predicted
 *            (writePos - used + capacity) % capacity from the absence of a read
 *            pointer, before this function was read; it computes exactly that.
 *            An independent prediction meeting its evidence is the strongest
 *            corroboration available without a byte-exact gate.
 * note     : like GetFreeSpan, *outRead is written only when the span is
 *            non-empty, and the count is reloaded for the return rather than
 *            reusing the register already holding it.
 */
int streamRingGetUsedSpan_Metropolis(StreamRing *ring, void **outRead)
{
    unsigned int used = ring->used;

    if (used != 0) {
        unsigned int readPos =
            (ring->writePos - used + ring->capacity) % ring->capacity;
        *outRead = ring->data + readPos;
    }
    return (int)ring->used;
}
