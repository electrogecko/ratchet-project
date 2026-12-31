// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

typedef struct {
    void *data;
    unsigned char *entries;
    volatile int head;
    volatile int count;
    int capacity;
} StreamDecodeWorkQueue;

void streamDecodeWorkQueueInit_Metropolis(
    StreamDecodeWorkQueue *queue, void *data, unsigned char *entries, int capacity)
{
    int i = 0;

    queue->count = 0;
    queue->data = data;
    queue->entries = entries;
    queue->capacity = capacity;
    queue->head = 0;

    for (; i < capacity; i++) {
        *(int *)(i * 0x27E40 + queue->entries) = 0;
        *(int *)(i * 0x27E40 + queue->entries + 4) = i;
    }
}
