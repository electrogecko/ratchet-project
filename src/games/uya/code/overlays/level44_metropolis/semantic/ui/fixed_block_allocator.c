/* UI engine fixed-block allocator lifecycle and group-buffer setup (Task 17,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_uiGroupBufferAllocators_Metropolis[]; /* 0x249390; two 0x1c-byte objects */
extern int g_uiGroupBufferAllocatorsInitialized_Metropolis;   /* 0x2493c8 */
extern unsigned char uiFixedBlockAllocatorVtable_Metropolis[];        /* 0x245f60 */
extern unsigned char uiFixedBlockAllocatorDestroyVtable_Metropolis[]; /* 0x245f78 */

extern void func_0x00118ed0(void (*callback)(void));
extern void cppOperatorDeleteNoop_Metropolis(void *object);

#define ALLOC_VTABLE(allocator) (*(void **)((unsigned char *)(allocator) + 0x00))
#define ALLOC_BUFFER(allocator) (*(unsigned char **)((unsigned char *)(allocator) + 0x04))
#define ALLOC_CAPACITY(allocator) (*(unsigned int *)((unsigned char *)(allocator) + 0x08))
#define ALLOC_BLOCK_SIZE(allocator) (*(unsigned int *)((unsigned char *)(allocator) + 0x0c))
#define ALLOC_USED_BYTES(allocator) (*(unsigned int *)((unsigned char *)(allocator) + 0x10))
#define ALLOC_LIVE_COUNT(allocator) (*(int *)((unsigned char *)(allocator) + 0x14))
#define ALLOC_FREE_LIST(allocator) (*(void **)((unsigned char *)(allocator) + 0x18))
#define ENGINE_STATE(engine) (*(unsigned char **)((unsigned char *)(engine) + 0x04))

/* uiFixedBlockAllocatorInitBuffer_Metropolis  7 instructions
 * proposed : uiFixedBlockAllocatorInitBuffer  == uiFixedBlockAllocatorInitBuffer_Metropolis 0x4df9a8
 * contract : (void *allocator, unsigned int blockSize, void *buffer,
 *             unsigned int capacityBytes) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : objdump pins a1 at +0x0c, a2 at +0x04, and a3 at +0x08; used bytes,
 *            live count, and free-list head are reset to zero
 */
void uiFixedBlockAllocatorInitBuffer_Metropolis(
    void *allocator,
    unsigned int blockSize,
    void *buffer,
    unsigned int capacityBytes)
{
    ALLOC_BUFFER(allocator) = buffer;
    ALLOC_CAPACITY(allocator) = capacityBytes;
    ALLOC_BLOCK_SIZE(allocator) = blockSize;
    ALLOC_LIVE_COUNT(allocator) = 0;
    ALLOC_FREE_LIST(allocator) = 0;
    ALLOC_USED_BYTES(allocator) = 0;
}

/* uiFixedBlockAllocatorConstruct_Metropolis  11 instructions
 * proposed : uiFixedBlockAllocatorConstruct  == uiFixedBlockAllocatorConstruct_Metropolis 0x4df9c8
 * contract : (void *allocator) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : installs vtable 0x245f60, clears all six state words, and returns the object
 */
void *uiFixedBlockAllocatorConstruct_Metropolis(void *allocator)
{
    ALLOC_VTABLE(allocator) = uiFixedBlockAllocatorVtable_Metropolis;
    ALLOC_BUFFER(allocator) = 0;
    ALLOC_CAPACITY(allocator) = 0;
    ALLOC_BLOCK_SIZE(allocator) = 0;
    ALLOC_FREE_LIST(allocator) = 0;
    ALLOC_USED_BYTES(allocator) = 0;
    ALLOC_LIVE_COUNT(allocator) = 0;
    return allocator;
}

/* uiFixedBlockAllocatorDestroy_Metropolis  12 instructions
 * proposed : uiFixedBlockAllocatorDestroy  == uiFixedBlockAllocatorDestroy_Metropolis 0x4df9f8
 * contract : (void *allocator, int destroyFlags) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : installs vtable 0x245f78 and invokes the empty scalar-delete shim only when
 *            destroy flag bit zero is set
 */
void uiFixedBlockAllocatorDestroy_Metropolis(void *allocator, int destroyFlags)
{
    ALLOC_VTABLE(allocator) = uiFixedBlockAllocatorDestroyVtable_Metropolis;
    if ((destroyFlags & 1) != 0) {
        cppOperatorDeleteNoop_Metropolis(allocator);
    }
}

/* uiFixedBlockAllocatorAlloc_Metropolis  26 instructions
 * proposed : uiFixedBlockAllocatorAlloc  == uiFixedBlockAllocatorAlloc_Metropolis 0x4dfa28
 * contract : (void *allocator) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : free-list nodes store their next pointer in the first word of returned storage;
 *            live-count overflow and corrupted free-list links are unchecked
 * evidence : allocation pops +0x18 first; otherwise it performs an unsigned capacity check
 *            on used+blockSize and returns buffer+the previous used-byte offset
 */
void *uiFixedBlockAllocatorAlloc_Metropolis(void *allocator)
{
    void *block = ALLOC_FREE_LIST(allocator);

    if (block != 0) {
        ALLOC_FREE_LIST(allocator) = *(void **)block;
        ALLOC_LIVE_COUNT(allocator)++;
        return block;
    }

    {
        unsigned int oldUsed = ALLOC_USED_BYTES(allocator);
        unsigned int newUsed = oldUsed + ALLOC_BLOCK_SIZE(allocator);
        if (newUsed <= ALLOC_CAPACITY(allocator)) {
            ALLOC_USED_BYTES(allocator) = newUsed;
            ALLOC_LIVE_COUNT(allocator)++;
            return ALLOC_BUFFER(allocator) + oldUsed;
        }
    }
    return 0;
}

/* uiFixedBlockAllocatorAllocSized_Metropolis  13 instructions
 * proposed : uiFixedBlockAllocatorAllocSized  == uiFixedBlockAllocatorAllocSized_Metropolis 0x4dfa90
 * contract : (void *allocator, unsigned int requestedBytes) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : rejects only requests larger than the configured block size, otherwise delegates
 *            to the unsized allocator
 */
void *uiFixedBlockAllocatorAllocSized_Metropolis(void *allocator, unsigned int requestedBytes)
{
    if (ALLOC_BLOCK_SIZE(allocator) < requestedBytes) {
        return 0;
    }
    return uiFixedBlockAllocatorAlloc_Metropolis(allocator);
}

/* uiFixedBlockAllocatorDeletingDtor_Metropolis  11 instructions
 * proposed : uiFixedBlockAllocatorDeletingDtor  == uiFixedBlockAllocatorDeletingDtor_Metropolis 0x4dfae8
 * contract : (void *allocator, int destroyFlags) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : the gp-relative vtable resolves to 0x245f78 and the remaining conditional-delete
 *            sequence matches the named destroy entry
 */
void uiFixedBlockAllocatorDeletingDtor_Metropolis(void *allocator, int destroyFlags)
{
    ALLOC_VTABLE(allocator) = uiFixedBlockAllocatorDestroyVtable_Metropolis;
    if ((destroyFlags & 1) != 0) {
        cppOperatorDeleteNoop_Metropolis(allocator);
    }
}

/* uiGetEngineGroupBufferAllocator_Metropolis  36 instructions
 * proposed : uiGetEngineGroupBufferAllocator  == uiGetEngineGroupBufferAllocator_Metropolis 0x4d4340
 * contract : (int groupIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : no range check protects the two-element allocator array
 * evidence : first use constructs exactly two 0x1c-byte objects, registers the raw cleanup
 *            callback at 0x4d42e0, then returns base + groupIndex*0x1c
 */
void *uiGetEngineGroupBufferAllocator_Metropolis(int groupIndex)
{
    int index;

    if (g_uiGroupBufferAllocatorsInitialized_Metropolis == 0) {
        for (index = 0; index < 2; index++) {
            uiFixedBlockAllocatorConstruct_Metropolis(
                g_uiGroupBufferAllocators_Metropolis + index * 0x1c);
        }
        g_uiGroupBufferAllocatorsInitialized_Metropolis = 1;
        func_0x00118ed0((void (*)(void))0x004d42e0);
    }
    return g_uiGroupBufferAllocators_Metropolis + groupIndex * 0x1c;
}

/* uiCreateEngineGroupBuffer_Metropolis  51 instructions
 * proposed : uiCreateEngineGroupBuffer  == uiCreateEngineGroupBuffer_Metropolis 0x4d4730
 * contract : (void *engine, int groupIndex, int capacityBytes, void *buffer,
 *             int blockSize) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : groupIndex is unchecked; negative block sizes and capacities pass the signed
 *            upper-bound tests and are stored as large unsigned allocator fields
 * evidence : objdump preserves the fifth argument in t0, rejects null buffers, block sizes
 *            >=400, capacities >0x31fff, and occupied allocator slots, then initializes the
 *            selected two-object singleton without validating groupIndex
 */
int uiCreateEngineGroupBuffer_Metropolis(
    void *engine,
    int groupIndex,
    int capacityBytes,
    void *buffer,
    int blockSize)
{
    unsigned char *state;
    void **allocatorSlot;
    void *allocator;

    if (buffer == 0 || blockSize >= 400 || capacityBytes > 0x31fff) {
        return 0;
    }

    state = ENGINE_STATE(engine);
    allocatorSlot = (void **)(state + 0x18 + groupIndex * 4);
    if (*allocatorSlot != 0) {
        return 0;
    }

    allocator = uiGetEngineGroupBufferAllocator_Metropolis(groupIndex);
    *allocatorSlot = allocator;
    allocator = uiGetEngineGroupBufferAllocator_Metropolis(groupIndex);
    uiFixedBlockAllocatorInitBuffer_Metropolis(
        allocator, (unsigned int)blockSize, buffer, (unsigned int)capacityBytes);
    return 1;
}
