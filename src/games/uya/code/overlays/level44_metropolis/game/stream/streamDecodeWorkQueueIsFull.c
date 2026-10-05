/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

typedef struct StreamDecodeWorkQueue {
    char pad[0xC];
    int head;
    int tail;
} StreamDecodeWorkQueue;

int streamDecodeWorkQueueIsFull_Metropolis(StreamDecodeWorkQueue *queue) {
    return queue->head == queue->tail;
}
