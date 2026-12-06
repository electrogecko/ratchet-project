/* shelf-compile-profile: g8_opt_stack */

#include "uya_overlay_types.h"

extern char D_2454C8[];
extern char D_2454E8[];
extern void func_118E98(const char *file, int line, const char *msg);

#define A_BASE      0x00
#define A_LIMIT     0x04
#define A_BLOCKSIZE 0x08
#define A_COUNT     0x0C
#define A_FREE_LIST 0x10
#define A_CURSOR    0x14

void guiInitLinearFreeListArena_Metropolis(void *arena, int blockSize, void *base,
                                           void *limit)
{
    char *a = (char *)arena;

    if ((unsigned int)blockSize < 4u) {
        func_118E98(D_2454C8, 38, D_2454E8);
    }
    *(void **)(a + A_BASE) = base;
    *(void **)(a + A_LIMIT) = limit;
    *(int *)(a + A_BLOCKSIZE) = blockSize;
    *(int *)(a + A_CURSOR) = 0;
    *(int *)(a + A_COUNT) = 0;
    *(void **)(a + A_FREE_LIST) = 0;
}
