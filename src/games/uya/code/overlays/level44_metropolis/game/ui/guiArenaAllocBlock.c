/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

extern char D_2454C8[];
extern char D_245510[];
extern void func_118E98(const char *file, int line, const char *msg);

#define A_BASE      0x00
#define A_LIMIT     0x04
#define A_BLOCKSIZE 0x08
#define A_CURSOR    0x0C
#define A_COUNT     0x10
#define A_FREE_LIST 0x14

void *guiArenaAllocBlock_Metropolis(void *arena)
{
    char *a = (char *)arena;
    void *head = *(void **)(a + A_FREE_LIST);
    int cursor, blockSize;

    if (head != 0) {
        *(void **)(a + A_FREE_LIST) = *(void **)head;
        *(int *)(a + A_COUNT) = *(int *)(a + A_COUNT) + 1;
        return head;
    }

    cursor = *(int *)(a + A_CURSOR);
    blockSize = *(int *)(a + A_BLOCKSIZE);
    if ((unsigned int)*(int *)(a + A_LIMIT) < (unsigned int)(cursor + blockSize)) {
        func_118E98(D_2454C8, 84, D_245510);
        return 0;
    }
    {
        char *ret = *(char **)(a + A_BASE) + cursor;
        *(int *)(a + A_CURSOR) = cursor + blockSize;
        *(int *)(a + A_COUNT) = *(int *)(a + A_COUNT) + 1;
        return ret;
    }
}
