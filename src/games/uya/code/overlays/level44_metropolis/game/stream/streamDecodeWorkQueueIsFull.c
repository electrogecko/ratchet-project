/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

int streamDecodeWorkQueueIsFull_Metropolis(void *queue)
{
    int tail = *(int *)((char *)queue + 16);
    __asm__ volatile("" : "+r"(tail));
    int head = *(int *)((char *)queue + 12);
    return head == tail;
}
