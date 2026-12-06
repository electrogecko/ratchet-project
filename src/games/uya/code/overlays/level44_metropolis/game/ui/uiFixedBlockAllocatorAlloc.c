/* shelf-compile-profile: sony991111_g8_o2 */

#include "uya_overlay_types.h"

#define ALLOC_BUFFER(alloc)     (*(unsigned char **)((unsigned char *)(alloc) + 0x04))
#define ALLOC_CAPACITY(alloc)   (*(unsigned int *)((unsigned char *)(alloc) + 0x08))
#define ALLOC_BLOCK_SIZE(alloc) (*(unsigned int *)((unsigned char *)(alloc) + 0x0C))
#define ALLOC_USED_BYTES(alloc) (*(unsigned int *)((unsigned char *)(alloc) + 0x10))
#define ALLOC_LIVE_COUNT(alloc) (*(int *)((unsigned char *)(alloc) + 0x14))
#define ALLOC_FREE_LIST(alloc)  (*(void **)((unsigned char *)(alloc) + 0x18))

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
            void *ret = ALLOC_BUFFER(allocator) + oldUsed;
            ALLOC_USED_BYTES(allocator) = newUsed;
            ALLOC_LIVE_COUNT(allocator)++;
            return ret;
        }
    }
    return 0;
}
