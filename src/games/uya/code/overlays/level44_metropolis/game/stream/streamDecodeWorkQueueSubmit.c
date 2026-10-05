/* shelf-compile-profile: opt_stack */

/* Stream Decode Work Queue (Write / Producer Side):
 * Manages reserving free buffer space and submitting newly loaded streaming data.
 *
 * streamDecodeWorkQueueGetFreeData_Metropolis:
 *   Returns pointer to the next free buffer slot (data + head * 0xD0000),
 *   or NULL if the queue is full. Slot stride is 0xD0000 bytes (851,968 B).
 *
 * streamDecodeWorkQueueSubmit_Metropolis:
 *   Thread-safe submission bracketed by semaphore lock/unlock (func_12CD60/func_12CDB0).
 *   Sets entry descriptor state to 2 (READY), increments ready count, and advances
 *   head index modulo capacity.
 */

void func_12CD60(void);
void func_12CDB0(void);

typedef struct StreamDecodeWorkQueue {
    char *data;
    char *entries;
    volatile int head;
    volatile int count;
    int capacity;
} StreamDecodeWorkQueue;

int streamDecodeWorkQueueIsFull_Metropolis(StreamDecodeWorkQueue *queue);

void streamDecodeWorkQueueSubmit_Metropolis(StreamDecodeWorkQueue *queue);
void *streamDecodeWorkQueueGetFreeData_Metropolis(StreamDecodeWorkQueue *queue);

void streamDecodeWorkQueueSubmit_Metropolis(StreamDecodeWorkQueue *queue) {
    func_12CD60();
    *(int *)(queue->entries + queue->head * 0x27E40) = 2;
    queue->count++;
    queue->head = (queue->head + 1) % queue->capacity;
    func_12CDB0();
}

void *streamDecodeWorkQueueGetFreeData_Metropolis(StreamDecodeWorkQueue *queue) {
    if (streamDecodeWorkQueueIsFull_Metropolis(queue)) {
        return 0;
    }
    return queue->data + queue->head * 0xD0000;
}
