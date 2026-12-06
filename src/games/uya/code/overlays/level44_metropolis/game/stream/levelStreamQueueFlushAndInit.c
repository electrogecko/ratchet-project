/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Stream Subsystem: Level Stream Queue Flush and Initialization
 *
 * Marks queued levels visited, resets head, and initializes queue through wrapper.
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

void levelStreamQueueMarkQueuedLevelsVisited_Metropolis(void *queue);
void levelStreamQueueInitWrapper_Metropolis(void *queue);

void levelStreamQueueFlushAndInit_Metropolis(void *queuePtr)
{
    LevelStreamQueue *queue = (LevelStreamQueue *)queuePtr;
    levelStreamQueueMarkQueuedLevelsVisited_Metropolis(queue);
    queue->field00 = 0;
    levelStreamQueueInitWrapper_Metropolis(queue);
}
