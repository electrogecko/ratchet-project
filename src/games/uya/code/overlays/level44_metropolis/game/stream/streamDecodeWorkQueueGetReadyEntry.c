/* shelf-compile-profile: opt_stack */

/* Stream Decode Work Queue (Read / Consumer Side):
 * Manages fetching and consuming decoded streaming work entries from the ring buffer.
 *
 * StreamDecodeWorkQueue layout:
 *   +0x00: data buffer base
 *   +0x04: entry descriptor array (each entry stride = 0x27E40 bytes = 162,880 B)
 *   +0x08: volatile int head       (write/producer index)
 *   +0x0C: volatile int count      (number of submitted ready entries)
 *   +0x10: int capacity            (maximum slots in queue)
 *
 * streamDecodeWorkQueueGetReadyEntry_Metropolis:
 *   Returns pointer to the oldest ready entry descriptor, or NULL if empty.
 *   Calculates read slot on demand: (head - count + capacity) % capacity.
 *
 * streamDecodeWorkQueueConsumeReady_Metropolis:
 *   Thread-safe decrement of the ready count once an entry has been processed.
 */

int streamDecodeWorkQueueIsEmpty_Metropolis(void *queue);

typedef struct StreamDecodeWorkQueue {
    char pad0[4];
    char *entries;
    volatile int head;
    volatile int count;
    int capacity;
} StreamDecodeWorkQueue;

void *streamDecodeWorkQueueGetReadyEntry_Metropolis(StreamDecodeWorkQueue *queue);
void streamDecodeWorkQueueConsumeReady_Metropolis(StreamDecodeWorkQueue *queue);

void *streamDecodeWorkQueueGetReadyEntry_Metropolis(StreamDecodeWorkQueue *queue) {
    if (streamDecodeWorkQueueIsEmpty_Metropolis(queue)) {
        return 0;
    }
    return queue->entries + ((queue->head - queue->count + queue->capacity) % queue->capacity) * 0x27E40;
}

void streamDecodeWorkQueueConsumeReady_Metropolis(StreamDecodeWorkQueue *queue) {
    if (queue->count > 0) {
        queue->count--;
    }
}
