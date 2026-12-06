/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    int id;
    int unk;
} StreamQueueEntry;

typedef struct {
    int pad00[2];
    StreamQueueEntry entries[10];
    int tail;
    int head;
} StreamQueue;

extern unsigned int D_001A4CD0[];

void levelStreamQueueMarkQueuedLevelsVisited_Metropolis(StreamQueue *q) {
    int i = q->head;
    while (i != q->tail) {
        int id = q->entries[i].id;
        if (id >= 0) {
            D_001A4CD0[(unsigned int)id / 4] |= 1 << (id & 0x1f);
        }
        i = (i + 1 != 10) ? i + 1 : 0;
    }
}
