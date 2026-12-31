// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001DD8A4

typedef struct {
    int offset;
    int size;
} StreamEntry;

typedef struct {
    int id;
    int base;
    StreamEntry entries[0];
} StreamTable;

extern int D_001DD8A4;
extern unsigned int D_001A4CD0[];
extern int D_25B7C0[];
extern StreamTable D_001F0B80[];
extern unsigned char D_001A5A47[];
extern int levelStreamNormalizeLevelIndex_Metropolis(int level);
extern void levelStreamQueueMarkQueuedLevelsVisited_Metropolis(void *queue);
extern void modeBeginLevelStream_Metropolis(int, int, int, int, int);

void modeRequestLevelStreamByIndex_Metropolis(int index)
{
    int level;

    if (index < 0) {
        D_001DD8A4 = 0;
        return;
    }

    level = levelStreamNormalizeLevelIndex_Metropolis(index);
    /* Retail marks the original index, using a four-index word stride. */
    D_001A4CD0[(unsigned)index / 4] |= 1u << (index & 31);
    levelStreamQueueMarkQueuedLevelsVisited_Metropolis(D_25B7C0);

    {
        StreamTable *table = D_001F0B80;
        int flag = D_001A5A47[0];
        /* Each level has a metadata entry followed by a stream entry. */
        int id = 2 * level + 1;
        StreamEntry *list = table->entries;
        register int offset __asm__("$9") = list[id].offset;
        int base = table->base;
        int size = table->entries[id].size;
        int queued = D_25B7C0[0];
        int special = level == 31;
        StreamEntry *info = &list[level * 2];

        modeBeginLevelStream_Metropolis(offset + base, size, (int)info,
                                        queued ? 0 : flag, special);
    }
}
