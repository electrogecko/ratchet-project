/* Level-stream request queue and level-index normalization
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct LevelStreamQueueEntry {
    int levelId;
    int requestKind;
} LevelStreamQueueEntry;

typedef struct LevelStreamQueue {
    int field00;
    int field04;
    LevelStreamQueueEntry entries[10];
    int writeIndex;                 /* +0x58 */
    int readIndex;                  /* +0x5c */
    int count;                      /* +0x60 */
    unsigned char pendingUiByte;    /* +0x64 */
    unsigned char reserved65[3];
    int pushMode;                   /* +0x68 */
    signed char dispatchLocked;     /* +0x6c */
} LevelStreamQueue;

extern unsigned int g_levelVisitedMap_Metropolis[];                    /* 0x1a4cd0 */
extern int g_modeCurrentGameplayMode_Metropolis;                       /* 0x2412a8 */
extern unsigned char g_levelIndexBoundaryTable_Metropolis[59];         /* 0x244eb0 */
extern unsigned char g_levelIndexTerminalBoundary_Metropolis;          /* 0x244eeb */

extern void func_0x0011d534(void *dst, int value, int bytes);
extern void levelStreamQueueInitWrapper_Metropolis(void *queue);
extern int vaModeRequestChange_Metropolis(
    int mode, int push, int argA, int argB, unsigned char *ackFlag);
int levelStreamQueuePop_Metropolis(
    void *queue, int *outLevelId, int *outRequestKind);
void levelStreamQueueMarkQueuedLevelsVisited_Metropolis(void *queue);

/* levelStreamQueueInit  18 instructions
 * contract : (queue) -> void; resets ring indices/count, fills ten entries with byte 0xcd, unlocks dispatch, and seeds push mode one
 * confidence: high -- offsets, exact 80-byte fill, byte/int fields, and store order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : fields zero/four and pending UI byte +0x64 are intentionally left untouched
 */
void levelStreamQueueInit_Metropolis(void *queuePtr)
{
    LevelStreamQueue *queue = (LevelStreamQueue *)queuePtr;
    queue->writeIndex = 0;
    queue->readIndex = 0;
    queue->count = 0;
    func_0x0011d534(queue->entries, 0xCD, 0x50);
    queue->dispatchLocked = 0;
    queue->pushMode = 1;
}

/* levelStreamQueuePop  39 instructions
 * contract : (queue,outLevel,outKind) -> bool; removes the oldest ring entry, clears it to -1, wraps at ten, and unlocks when count reaches zero
 * confidence: high -- empty gate, decrement/store order, output order, repeated live read-index loads, clear values, wrap, and return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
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

/* levelStreamQueuePush  29 instructions
 * contract : (queue,levelId) -> bool; appends an unlocked request when capacity remains and classifies ids below 100 as kind zero, all others as kind one
 * confidence: high -- full/lock gates, signed threshold, entry fields, index wrap, count increment, and returns are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int levelStreamQueuePush_Metropolis(void *queuePtr, int levelId)
{
    LevelStreamQueue *queue = (LevelStreamQueue *)queuePtr;
    int next;
    if (queue->count == 10 || queue->dispatchLocked != 0)
        return 0;
    queue->entries[queue->writeIndex].levelId = levelId;
    queue->entries[queue->writeIndex].requestKind = levelId >= 100;
    next = queue->writeIndex + 1;
    if (next == 10) next = 0;
    ++queue->count;
    queue->writeIndex = next;
    return 1;
}

/* levelStreamQueueMarkQueuedLevelsVisited  30 instructions
 * contract : (queue) -> void; walks read index to write index and marks every nonnegative queued level in the overlapping visited map
 * confidence: high -- index traversal/wrap, signed level gate, word address, bit selection, and read/OR/write are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a full ring has equal read/write indices and therefore marks no entries despite count ten
 *
 * The visited-map layout is intentionally unusual: the word address advances
 * by `(level & ~3)` bytes while the bit uses `level & 31`.
 */
void levelStreamQueueMarkQueuedLevelsVisited_Metropolis(void *queuePtr)
{
    LevelStreamQueue *queue = (LevelStreamQueue *)queuePtr;
    int index = queue->readIndex;
    while (index != queue->writeIndex) {
        int level = queue->entries[index].levelId;
        if (level >= 0) {
            unsigned int *word = (unsigned int *)(
                (unsigned char *)g_levelVisitedMap_Metropolis +
                ((unsigned int)level & ~3u));
            *word |= 1u << ((unsigned int)level & 31);
        }
        ++index;
        if (index == 10) index = 0;
    }
}

/* levelStreamQueueFlushAndInit  12 instructions
 * contract : (queue) -> void; marks queued levels visited, clears field zero, then reinitializes through the retail wrapper
 * confidence: high -- call/store/call order and preserved queue pointer are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelStreamQueueFlushAndInit_Metropolis(void *queuePtr)
{
    LevelStreamQueue *queue = (LevelStreamQueue *)queuePtr;
    levelStreamQueueMarkQueuedLevelsVisited_Metropolis(queue);
    queue->field00 = 0;
    levelStreamQueueInitWrapper_Metropolis(queue);
}

/* levelStreamQueueDispatchNext  50 instructions
 * contract : (queue) -> bool; pops one request, selects push mode from current gameplay mode, maps kinds zero/one to mode requests, resets the queue on negative request results, and returns result==0
 * confidence: high -- byte writes, pop outputs, mode-one/two push selection, both request lane maps, hidden fifth null lane, negative reset, and normalized result are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : request kinds other than zero/one issue no request and return true because the seeded result is zero
 */
int levelStreamQueueDispatchNext_Metropolis(void *queuePtr)
{
    LevelStreamQueue *queue = (LevelStreamQueue *)queuePtr;
    int levelId = 0;
    int requestKind = 0;
    int result = 0;
    int pushMode;

    if (queue->count == 0)
        return 0;
    queue->pendingUiByte = 0;
    queue->dispatchLocked = 1;
    levelStreamQueuePop_Metropolis(queue, &levelId, &requestKind);
    pushMode = (g_modeCurrentGameplayMode_Metropolis == 1 ||
                g_modeCurrentGameplayMode_Metropolis == 2) ? 2 : 1;
    queue->pushMode = pushMode;

    if (requestKind == 0)
        result = vaModeRequestChange_Metropolis(1, pushMode, 0, levelId, 0);
    else if (requestKind == 1)
        result = vaModeRequestChange_Metropolis(2, pushMode, levelId, 0, 0);

    if (result < 0)
        levelStreamQueueInitWrapper_Metropolis(queue);
    return result == 0;
}

/* levelStreamNormalizeLevelIndex  26 instructions
 * contract : (levelIndex) -> normalized; leaves ids below 100 alone, otherwise subtracts a terminal or highest qualifying nonzero boundary
 * confidence: high -- signed threshold, terminal fast path, descending 58..0 scan, zero skip, comparison, subtraction, and unchanged fallback are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int levelStreamNormalizeLevelIndex_Metropolis(int levelIndex)
{
    int i;
    if (levelIndex < 100)
        return levelIndex;

    if (levelIndex >= (int)g_levelIndexTerminalBoundary_Metropolis &&
        g_levelIndexTerminalBoundary_Metropolis != 0)
        return levelIndex - (int)g_levelIndexTerminalBoundary_Metropolis;

    for (i = 58; i >= 0; --i) {
        unsigned int boundary = g_levelIndexBoundaryTable_Metropolis[i];
        if (boundary != 0 && levelIndex >= (int)boundary)
            return levelIndex - (int)boundary;
    }
    return levelIndex;
}
