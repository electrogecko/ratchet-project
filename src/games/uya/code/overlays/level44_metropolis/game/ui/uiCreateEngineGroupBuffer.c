/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

typedef struct {
    char pad[24];
    int arr[1];
} UiEngineBufs;

typedef struct {
    int unk0;
    UiEngineBufs *unk4;
} UiEngine;

int uiGetEngineGroupBufferAllocator_Metropolis(int);
void uiFixedBlockAllocatorInitBuffer_Metropolis(int, int, int, int);

int uiCreateEngineGroupBuffer_Metropolis(UiEngine *eng, int idx, int size, int a3, int count) {
    if (a3 != 0 && count < 400) {
        if (size > 0x31fff) {
            return 0;
        }
        if (eng->unk4->arr[idx] != 0) {
            return 0;
        }
        eng->unk4->arr[idx] = uiGetEngineGroupBufferAllocator_Metropolis(idx);
        uiFixedBlockAllocatorInitBuffer_Metropolis(uiGetEngineGroupBufferAllocator_Metropolis(idx), count, a3, size);
        return 1;
    }
    return 0;
}
