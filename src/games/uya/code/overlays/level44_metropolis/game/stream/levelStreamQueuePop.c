/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Stream Subsystem: Level Stream Queue Pop
 *
 * Removes oldest stream request from ring buffer and advances read index.
 */

typedef struct LevelStreamRequest {
    int levelId;
    int requestKind;
} LevelStreamRequest;

typedef struct LevelStreamQueue {
    int field00;
    int field04;
    LevelStreamRequest entries[10];
    int writeIndex;
    int readIndex;
    int count;
    unsigned char pendingUiByte;
    unsigned char reserved65[3];
    int pushMode;
    signed char dispatchLocked;
} LevelStreamQueue;

int levelStreamQueuePop_Metropolis(
    void *queuePtr, int *outLevelId, int *outRequestKind)
{
    LevelStreamQueue *queue = (LevelStreamQueue *)queuePtr;
    int next;
    if (queue->count == 0)
        return 0;

    --queue->count;
    if (queue->count == 0)
        queue->dispatchLocked = 0;
    *outLevelId = queue->entries[queue->readIndex].levelId;
    *outRequestKind = queue->entries[queue->readIndex].requestKind;
    queue->entries[queue->readIndex].levelId = -1;
    queue->entries[queue->readIndex].requestKind = -1;
    next = queue->readIndex + 1;
    if (next == 10) next = 0;
    queue->readIndex = next;
    return 1;
}
