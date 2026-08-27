/* StreamDmaRing -- semantic reconstruction (Task 13, stream cluster).
 *
 * SEMANTIC, NOT BYTE-EXACT. Not linked. See .agents/tasks/13_semantic_reconstruction.md.
 *
 * *** CONCURRENCY RISK -- read before promoting or trusting this ***
 *
 * Every accessor here brackets its field access with func_1262A0 and
 * func_126280, which acquire and release a handle held at +0x40. The IOP writes
 * this structure by DMA while the EE reads it, so those brackets are load
 * bearing: the fields are shared mutable state, not ordinary memory.
 *
 * The C below expresses the *logic* correctly but does NOT reproduce that
 * guarantee. Nothing marks the fields volatile, so an optimiser is free to hoist
 * a load out of the critical section or fold two reads into one. That is exactly
 * the hazard Task 13 warns about for DMA-adjacent code.
 *
 * Treat this file as documentation of behaviour, not as code to run. Anyone
 * promoting it must reintroduce the ordering guarantee deliberately.
 *
 * DMA-driving members originally excluded from this file are being reconstructed in focused
 * companion shelves, with MMIO ordering and concurrency risks stated beside each implementation.
 */

typedef struct StreamDmaRing {
    void *buffer;            /* +0x00  [inferred] Init stores its 2nd argument   */
    unsigned int dmaAddr;    /* +0x04  [inferred] (arg & 0x0FFFFFFF) | 0x20000000 */
    unsigned int sectorCount;/* +0x08  [inferred] Init stores its 4th argument   */
    char unk_0c[0x4];        /* +0x0c                                            */
    unsigned int sectorsDone;/* +0x10  [inferred] scaled by 2048 when read       */
    unsigned int byteOffset; /* +0x14  [inferred] added to the scaled sector count*/
    unsigned int byteSize;   /* +0x18  [inferred] sectorCount << 11              */
    char unk_1c[0x24];       /* +0x1c                                            */
    int lock;                /* +0x40  [inferred] handle passed to the bracket   */
    char unk_44[0x4];        /* +0x44                                            */
    unsigned long long produced; /* +0x48 [inferred] 64-bit; Init zeroes with sd */
    unsigned int unk_50;     /* +0x50  [inferred] Init stores its 5th argument   */
    unsigned int unk_54;     /* +0x54  [inferred] Init stores its 6th argument   */
} StreamDmaRing;

/* The 2048-byte shift is a CD/DVD sector, which is what makes `sectorCount` and
 * `byteSize` a consistent pair rather than two unrelated counters. */
#define STREAM_SECTOR_SHIFT 11

extern void streamDmaRingReset_Metropolis(StreamDmaRing *ring);
extern void streamLockAcquire(int handle);   /* func_1262A0 */
extern void streamLockRelease(int handle);   /* func_126280 */

/* streamDmaRingGetProducedByteCount  19 instructions
 * contract : (ring) -> int bytes produced so far
 * confidence: high -- every instruction accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : reads two fields the IOP mutates; see the concurrency note above
 * note     : the result is reconstructed from a sector count and a byte offset
 *            rather than read from a single field, which is why both must be
 *            sampled inside one critical section.
 */
int streamDmaRingGetProducedByteCount_Metropolis(StreamDmaRing *ring)
{
    int produced;

    streamLockAcquire(ring->lock);
    produced = (int)((ring->sectorsDone << STREAM_SECTOR_SHIFT) + ring->byteOffset);
    streamLockRelease(ring->lock);

    return produced;
}

/* streamDmaRingProduceBytes  21 instructions
 * contract : (ring, int count)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : read-modify-write of two IOP-visible fields; see above
 * note     : advances the in-sector offset and a separate 64-bit lifetime total.
 *            The total is 64-bit where the offset is 32-bit, so it is a running
 *            counter rather than a position.
 */
void streamDmaRingProduceBytes_Metropolis(StreamDmaRing *ring, int count)
{
    streamLockAcquire(ring->lock);
    ring->byteOffset = ring->byteOffset + (unsigned int)count;
    ring->produced = ring->produced + (unsigned long long)count;
    streamLockRelease(ring->lock);
}

/* streamDmaRingInit  30 instructions
 * contract : (ring, void *buffer, unsigned physAddr, unsigned sectors,
 *             unsigned a5, unsigned a6) -> int, always 1
 * confidence: medium -- the field stores are all accounted for, but the stack
 *            structure passed to func_126260 is not reconstructed, and what that
 *            call creates (the handle stored at +0x40) is inferred from how the
 *            accessors use it rather than observed.
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : builds a hardware address. +0x04 is (physAddr & 0x0FFFFFFF) with
 *            0x20000000 set, which on the PS2 selects the uncached mirror of
 *            main RAM. That constant is not arbitrary and must not be
 *            "simplified" -- it is what makes the buffer safe for DMA.
 * unknowns : +0x0c, +0x1c..0x3c, +0x44 are never touched by any function read
 *            so far, so the struct's true extent is still open past +0x58.
 */
extern int streamLockCreate(void *desc);     /* func_126260 */

int streamDmaRingInit_Metropolis(StreamDmaRing *ring, void *buffer,
                                 unsigned int physAddr, unsigned int sectors,
                                 unsigned int a5, unsigned int a6)
{
    int desc[3];

    ring->buffer = buffer;
    ring->unk_50 = a5;
    ring->unk_54 = a6;
    ring->dmaAddr = (physAddr & 0x0FFFFFFF) | 0x20000000;
    ring->byteSize = sectors << STREAM_SECTOR_SHIFT;
    ring->sectorCount = sectors;

    desc[1] = 1;
    desc[2] = 1;
    ring->lock = streamLockCreate(desc);

    streamDmaRingReset_Metropolis(ring);
    ring->produced = 0;

    return 1;
}
