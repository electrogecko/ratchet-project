#include "uya_overlay_types.h"

void streamDecodeWorkQueueReset_Metropolis(void *queue)
{
    __asm__ volatile(".set noreorder");
    *(int *)((char *)queue + 12) = 0;
    __asm__ volatile("" : : "r"(queue));
    *(int *)((char *)queue + 8) = 0;
    __asm__ volatile(".set reorder");
}
