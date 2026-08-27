/* Proposed types for the guber cluster (Task 13).
 *
 * PROPOSAL ONLY -- not included by any build. Same provenance convention as
 * proposed/stream.h. Introduced when the guberMobyQueue* functions needed both
 * GuberObject and GuberEvent in one file; the copies still inside
 * semantic/guber/event.c and object_uid.c should be folded into this header by a
 * consolidation pass. Until then, this header is authoritative and those copies
 * must not diverge from it.
 */
#ifndef UYA_PROPOSED_GUBER_H
#define UYA_PROPOSED_GUBER_H

/* Constrained by guberEventReset, SetTiming, WriteBytes, ReadBytes and
 * DispatchToObject. Size is proven: Reset's last field is +0x58. */
typedef struct GuberEvent {
    unsigned int packed;         /* +0x00 [inferred] bits 4-9 payload length,
                                  *                  bits 13+ duration in frames  */
    unsigned int setFrame;       /* +0x04 [inferred] frame when SetTiming ran      */
    int targetUID;               /* +0x08 [inferred] DispatchToObject resolves it  */
    unsigned char payload[0x40]; /* +0x0c [inferred] poisoned 0xCDCDCDCD by Reset  */
    int deadlineFrame;           /* +0x4c [inferred] setFrame + (packed >> 13)     */
    int owner;                   /* +0x50 [inferred] Reset writes -1, not 0        */
    unsigned char readCursor;    /* +0x54 [inferred] payload read offset           */
    unsigned char flag55;        /* +0x55                                          */
    unsigned char pad56[0x2];    /* +0x56                                          */
    struct GuberEvent *next;     /* +0x58 [inferred] free list; Reset leaves it    */
} GuberEvent;

typedef char uya_assert_GuberEvent[(sizeof(GuberEvent) == 0x5C) ? 1 : -1];

/* Object sizes are PER FAMILY, and the header is exactly the smallest of them.
 *
 * The stride table at 0x246080, read out of the overlay ROM, gives families 1-7:
 *
 *   family    1    2    3    4    5    6    7
 *   stride  128   28   24   84   72   24   84
 *
 * (Index 0 reads 17152, which is not a plausible stride. Family 0 is the one
 * guberObjectPoolsInitAll does not initialise, so entry 0 is most likely not a
 * stride at all. Recorded, not explained.)
 *
 * CORRECTION. An earlier version of this comment argued that the smallest stride,
 * 24 = 0x18, bounds the header from below and therefore proves it. That is too
 * strong. The object *count* table at 0x246060 -- read by guberObjectPoolInitFamily5
 * and confirmed in the ROM -- is { 0, 0, 0, 0, 0, 0, 0, 512 }. Only family 7 is
 * ever instantiated in this overlay, so the strides for families 1-6 are
 * configuration for families with no instances.
 *
 * They still corroborate the header, but as design intent rather than as a runtime
 * bound: whoever wrote the table believed a 24-byte guber object was legal. The
 * header itself remains evidenced the original way, by the six fields
 * guberObjectCreateFromUID splices, marks and dispatches.
 *
 * Metropolis is a multiplayer level, and family 7 is the networked-moby family.
 * A level using only one family is consistent with that, and these tables are
 * per-overlay configuration rather than engine-wide constants.
 *
 * Everything past +0x18 is family-specific. That is why the two structs are split
 * here rather than padded into one, and it retroactively explains
 * guberMobyIsLocallyControlled testing `family == 7` *before* reading +0x2c: that
 * is a type check, not an optimisation. A single flat GuberObject would have made
 * that test look redundant and invited someone to delete it.
 *
 * Constrained by guberObjectPackUid, IsLocallyOwned, ReserveNextUid,
 * CreateFromUID and DispatchActiveCallbacks.
 */
typedef struct GuberObject {
    unsigned int uidWord;      /* +0x00 [inferred] full UID; generation in 12-23  */
    int owner;                 /* +0x04 [inferred] -1 when unowned                */
    int state;                 /* +0x08 [inferred] 1 active; 2 or 0 recyclable    */
    struct GuberObject *next;  /* +0x0c [inferred] free list and active list      */
    struct GuberObject *prev;  /* +0x10 [inferred]                                */
    void **functions;          /* +0x14 [inferred] vtable; slots +0x08 init,
                                *                  +0x0c tick, +0x14 event       */
} GuberObject;

typedef char uya_assert_GuberObject[(sizeof(GuberObject) == 0x18) ? 1 : -1];

/* Family 7 -- the family dynamic mobies are created in, and the only family this
 * overlay instantiates. Stride 84 = 0x54, confirmed three independent ways:
 * the stride table's entry 7, the count table's 512 entries, and
 * guberMobyHandlePlayerLeft iterating 0xA800 bytes from 0x33fcc8 in steps of 0x54
 * (0xA800 / 0x54 == 512 exactly).
 *
 * Every field below +0x18 belongs to this family alone.
 *
 * Constrained by the guberMobyQueue* family, guberMobyMasterInitCallback and
 * guberMobyIsLocallyControlled.
 */
typedef struct GuberMobyObject {
    GuberObject base;            /* +0x00                                         */
    void *moby;                  /* +0x18 [inferred] handed to vaGetMobyFunctions  */
    unsigned short mobyTag;      /* +0x1c [inferred] copied from moby +0x34 (lhu)  */
    unsigned short pad1e;        /* +0x1e                                          */
    void *mobyFunc;              /* +0x20 [inferred] cached moby table slot +0x08  */
    char unk_24[0x8];            /* +0x24            unobserved                    */
    unsigned char controlFlag;   /* +0x2c [inferred] gates the family-7 control
                                  *                  path; set from CreateDynamic  */
    unsigned char pad2d[0x3];    /* +0x2d                                          */
    int masterDeadlineFrame;     /* +0x30 [inferred] Grant/Transfer write
                                  *                  ev->setFrame + (packed >> 13) */
    int masterHandle;            /* +0x34 [inferred] compared against a base-exe
                                  *                  global; reset to -1           */
    /* +0x38..+0x48 are five consecutive ints that guberMobyDeleteAndMobyDelete
     * clears to -1 as a block. masterPeer is the last of them and is the only one
     * with an independently known use, so the group is left as separate fields
     * rather than declared an array -- five -1 stores in a row is suggestive, not
     * proof, and an array would assert a stride nothing has shown. */
    int unk_38;                  /* +0x38 [inferred] reset to -1                   */
    int unk_3c;                  /* +0x3c [inferred] reset to -1                   */
    int unk_40;                  /* +0x40 [inferred] reset to -1                   */
    int unk_44;                  /* +0x44 [inferred] reset to -1                   */
    int masterPeer;              /* +0x48 [inferred] copied into ev->owner by
                                  *                  QueueMasterRelease/Transfer   */
    int unk_4c;                  /* +0x4c [inferred] reset to -1                   */
    unsigned char flag50;        /* +0x50 [inferred] cleared on delete             */
    unsigned char flag51;        /* +0x51 [inferred] set to 1 on delete            */
    unsigned char pad52[0x2];    /* +0x52            stride is 0x54                */
} GuberMobyObject;

typedef char uya_assert_GuberMobyObject[(sizeof(GuberMobyObject) == 0x54) ? 1 : -1];

/* Master records. A separate object with its own 8-entry family array and its own
 * function table -- not a GuberObject with extra fields, since the two disagree on
 * every offset they share (next at +0x04 here and +0x0c there; function table at
 * +0x0c here and +0x14 there).
 *
 * Constrained by guberMasterDispatchActiveCallbacks and guberMobyMasterInitCallback.
 */
typedef struct GuberMaster {
    unsigned int uid;          /* +0x00 [inferred] resolved via vaGuberGetObjectByUID */
    struct GuberMaster *next;  /* +0x04 [verified] pool init writes the forward link */
    struct GuberMaster *prev;  /* +0x08 [verified] pool init writes the back link    */
    void **functions;          /* +0x0c [verified] pool init seeds it; slot +0x10 tick */
    void *moby;                /* +0x10 [inferred] copied from GuberMobyObject.moby   */
    void *handler;             /* +0x14 [inferred] cached table slot +0x0c, or 0      */
    int unk_18;                /* +0x18 [inferred] cleared on both paths              */
} GuberMaster;

/* Size is proven, not inferred: the master stride table at 0x246150 reads 28 for
 * family 7, and 28 == 0x1c is exactly the struct below. The +0x04/+0x08 links are
 * marked verified because guberMasterPoolInitFamily* writes both of them
 * explicitly -- null at the two ends, neighbour pointers in between -- which is
 * independent of the dispatch loop that only ever reads +0x04. */
typedef char uya_assert_GuberMaster[(sizeof(GuberMaster) == 0x1c) ? 1 : -1];

/* Only family 7 has masters. The count table at 0x246130 reads
 * { 0, 0, 0, 0, 0, 0, 0, 512 }, so seven of the eight guberMasterPoolInitFamily*
 * functions run their loop zero times. Their per-family storage bases sit only
 * 0x18 apart in memory, which would overlap badly if they were ever populated --
 * they are not, so it is harmless. Worth knowing before treating those eight
 * bases as an array of pools. */
#define GUBER_MASTER_FAMILY        7
#define GUBER_MASTER_POOL_COUNT  512

/* Event type codes, from the second argument to vaGuberEventCreate. The four
 * queueing functions enumerate 0-3 with no gaps, which is why these are stated
 * as an enumeration rather than as four unrelated constants. */
#define GUBER_EVENT_DYNAMIC_CREATE  0
#define GUBER_EVENT_MASTER_GRANT    1
#define GUBER_EVENT_MASTER_RELEASE  2
#define GUBER_EVENT_MASTER_TRANSFER 3

/* Four parallel per-family arrays, and they tile exactly:
 *
 *   0x2494c0  object active-list heads    8 * 4 = 0x20
 *   0x2494e0  object free-list heads      8 * 4 = 0x20
 *   0x249500  object storage bases        8 * 4 = 0x20
 *   0x249520  master active-list heads
 *
 * Each array's end is the next one's start. The family count was first taken from
 * a loop bound (`slti $v0, $v1, 8`); the tiling confirms it independently, so it
 * is a fact about the data layout rather than about one loop.
 */
#define GUBER_FAMILY_COUNT 8

#endif /* UYA_PROPOSED_GUBER_H */
