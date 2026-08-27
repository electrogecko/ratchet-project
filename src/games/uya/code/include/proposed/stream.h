/* Proposed types for the stream cluster (Task 13).
 *
 * PROPOSAL ONLY -- not included by any build. A consolidation pass merges these
 * into uya_overlay_types.h. Provenance per field:
 *
 *   [verified] a byte-exact shelf uses it by name and the image still matches
 *   [inferred] deduced from access patterns; the deriving functions are named
 *   [horizon]  imported from horizon-uya-patch (MIT, commit da170e9)
 *
 * An offset is a fact about the binary; a field name is a hypothesis. Where two
 * sources disagree on a name, either is fine. Disagreeing offsets are a defect.
 */

#ifndef UYA_PROPOSED_STREAM_H
#define UYA_PROPOSED_STREAM_H

/* Bounded work queue of decode buffers.
 *
 * Five functions constrain this and agree with each other:
 *   streamDecodeWorkQueueReset          zeroes +0x0c then +0x08
 *   streamDecodeWorkQueueIsEmpty        +0x0c == 0
 *   streamDecodeWorkQueueIsFull         +0x0c == +0x10
 *   streamDecodeWorkQueueConsumeReady   if (+0x0c > 0) --+0x0c
 *   streamDecodeWorkQueueGetFreeData    full ? 0 : +0x00 + (+0x08 * 0xD0000)
 *
 * Reset clearing both, IsEmpty testing the same field against zero and IsFull
 * testing it against +0x10, is only consistent if +0x0c is an occupancy count and
 * +0x10 its limit. Nothing observed distinguishes a ring from a stack, so the
 * names avoid claiming either.
 */
typedef struct StreamDecodeWorkQueue {
    void *dataBase;      /* +0x00  [inferred] GetFreeData adds the slot offset to it */
    char unk_04[0x4];    /* +0x04             never touched by any function read     */
    int slotIndex;       /* +0x08  [inferred] Reset zeroes it; GetFreeData scales it */
    int readyCount;      /* +0x0c  [verified] IsEmpty/IsFull compare it; Consume--   */
    int capacity;        /* +0x10  [verified] IsFull compares readyCount against it  */
} StreamDecodeWorkQueue;

/* Slot stride used by GetFreeData: 0xD0000 = 851,968 bytes.
 * Recorded as observed. Large for a queue entry, which is consistent with these
 * being streamed media buffers, but nothing here proves what they hold. */
#define STREAM_DECODE_SLOT_STRIDE 0xD0000

/* Reader front end.
 *
 * Two independent lines of evidence for the embedded ring at +0x48:
 *   streamReaderGetProducedByteCount, streamReaderProduceBytes and
 *   streamReaderGetWriteSpans each delegate to a streamDmaRing* function with
 *   (char *)reader + 72, and streamReaderQueueSpan reads a0+0x48 directly.
 * All four are byte-exact reconstructions, so the offset is proven.
 */
typedef struct StreamReader {
    char unk_00[0x48];   /* +0x00                                                  */
    char dmaRing[0x60];  /* +0x48  [verified] embedded DMA ring; extent NOT known   */
    char unk_a8[0x0];    /* placeholder -- see note below                           */
    int state;           /* +0xa8  [verified] Get/SetState read it; RequestAbort=1  */
} StreamReader;

/* NOTE: StreamReader is deliberately not size-asserted. The ring's extent at
 * +0x48 is unknown -- only its start is proven -- so the 0x60 above is a
 * placeholder chosen to reach the next known field, not a measurement.
 * The ring is now known to span at least 0x58 (see StreamDmaRing below),
 * which puts its end between +0xa0 and +0xa8 -- consistent with state at
 * +0xa8 but not yet pinning whether padding sits between them. Do not
 * promote this struct to the shared header until the ring is characterised;
 * a wrong interior size would be inherited by everything that includes it. */

/* Byte ring with its control block placed *after* the storage.
 *
 * Every function begins `lui $v0, 5; addu $a0, $a0, $v0`, forming base+0x50000,
 * then addresses 0x0/0x4/0x8 from there. Init writes 0x50000 into +0x50008, so
 * the capacity it records equals the storage the layout implies -- two
 * independent facts agreeing, which is why this struct is stated with confidence
 * while StreamReader above is not.
 *
 * Constrained by streamRingInit, GetFreeSpan, Produce and Consume.
 *
 * No read pointer is stored. The read position is derivable as
 * (writePos - used + capacity) % capacity, which is why Consume adjusts only the
 * count.
 */
typedef struct StreamRing {
    char data[0x50000];        /* +0x00000 [inferred] storage                     */
    unsigned int writePos;     /* +0x50000 [inferred] offset into data, wrapped   */
    unsigned int used;         /* +0x50004 [inferred] bytes currently held        */
    unsigned int capacity;     /* +0x50008 [inferred] Init sets it to 0x50000     */
} StreamRing;

typedef char uya_assert_StreamRing[(sizeof(StreamRing) == 0x5000C) ? 1 : -1];

/* DMA ring shared with the IOP. Fields are written by DMA while the EE reads
 * them, and every accessor brackets access with a lock held at +0x40, so these
 * are shared mutable state rather than ordinary memory.
 *
 * Constrained by streamDmaRingInit, GetProducedByteCount and ProduceBytes. The
 * genuinely DMA-driving functions (PumpToIop, ResumeIopDma, SnapshotIopState,
 * PopSpan) are deliberately not reconstructed.
 */
typedef struct StreamDmaRing {
    void *buffer;                /* +0x00 [inferred] Init's 2nd argument         */
    unsigned int dmaAddr;        /* +0x04 [inferred] (phys & 0x0FFFFFFF) | 0x20000000 */
    unsigned int sectorCount;    /* +0x08 [inferred] Init's 4th argument         */
    char unk_0c[0x4];            /* +0x0c                                        */
    unsigned int sectorsDone;    /* +0x10 [inferred] scaled by 2048 when read    */
    unsigned int byteOffset;     /* +0x14 [inferred] added to the scaled count   */
    unsigned int byteSize;       /* +0x18 [inferred] sectorCount << 11           */
    char unk_1c[0x24];           /* +0x1c                                        */
    int lock;                    /* +0x40 [inferred] handle for the bracket      */
    char unk_44[0x4];            /* +0x44                                        */
    unsigned long long produced; /* +0x48 [inferred] 64-bit; Init zeroes with sd */
    unsigned int unk_50;         /* +0x50 [inferred] Init's 5th argument         */
    unsigned int unk_54;         /* +0x54 [inferred] Init's 6th argument         */
} StreamDmaRing;

/* Not size-asserted: +0x0c, +0x1c..0x3c and +0x44 are never read by any function
 * examined, so the extent past +0x58 is unknown. It is at least 0x58. */

/* Mode-driven staging buffer between the DMA ring and the decoder.
 *
 * Constrained by Init (13 field stores), Reset (8) and HasEnoughBuffered (3),
 * which corroborate each other: every offset Reset clears is one Init clears,
 * and the fields Init sets from arguments are exactly the ones Reset leaves
 * alone. That symmetry is the evidence for which fields are configuration and
 * which are running state.
 */
typedef struct StreamScratch {
    int state;               /* +0x00 [inferred] cleared by Init and Reset      */
    int mode;                /* +0x04 [inferred] Init's 4th argument; 2, 3 or 4 */
    char unk_08[0x28];       /* +0x08                                            */
    int unk_30;              /* +0x30 [inferred] cleared by both                */
    void *source;            /* +0x34 [inferred] Init's 2nd argument            */
    int unk_38;              /* +0x38 [inferred] cleared by both                */
    int unk_3c;              /* +0x3c [inferred] cleared by both                */
    int unk_40;              /* +0x40 [inferred] Init's 3rd argument            */
    int unk_44;              /* +0x44 [inferred] cleared by both                */
    int handle;              /* +0x48 [inferred] allocation result              */
    int threshold;           /* +0x4c [inferred] mode 2 -> 0x6000, 3 -> 0x400, else 0xC000 */
    int buffered;            /* +0x50 [inferred] compared against threshold     */
    char unk_54[0x4];        /* +0x54                                            */
    int unk_58;              /* +0x58 [inferred] cleared by both                */
    int unk_5c;              /* +0x5c [inferred] cleared by both                */
} StreamScratch;

/* Not size-asserted: PumpMode3 reads +0x60, so the extent is past 0x60 and
 * unknown. */

#endif /* UYA_PROPOSED_STREAM_H */
