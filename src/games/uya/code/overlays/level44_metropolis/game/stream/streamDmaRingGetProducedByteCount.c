/* shelf-compile-profile: opt_stack */
/* Subsystem: stream | Shelf: streamDmaRingGetProducedByteCount */

#include "uya_overlay_types.h"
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