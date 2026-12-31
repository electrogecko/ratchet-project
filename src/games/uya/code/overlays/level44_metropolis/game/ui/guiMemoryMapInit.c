typedef struct { // 0x24ee0
    /* 0x00000 */ void *next;
    /* 0x00004 */ int blocks[1800][4];
    /* 0x07084 */ int pad[3];
    /* 0x07090 */ unsigned char widgets[0x1fc90 - 0x7090];
    /* 0x1fc90 */ unsigned char arena[24];
    /* 0x1fca8 */ unsigned char hud[0x24d98 - 0x1fca8];
    /* 0x24d98 */ int size;
    /* 0x24d9c */ int a;
    /* 0x24da0 */ int b;
    /* 0x24da4 */ int c;
    /* 0x24da8 */ int d;
    /* 0x24dac */ int e;
    /* 0x24db0 */ int f;
    /* 0x24db4 */ int g;
    /* 0x24db8 */ int h;
    /* 0x24dbc */ int i;
    /* 0x24dc0 */ char scratch[32];
    /* 0x24de0 */ char text[256];
} Map;

typedef struct { // 0x08
    /* 0x00 */ int start;
    /* 0x04 */ int count;
} Asset;

typedef struct { // 0x73a8
    /* 0x0000 */ int pad[4693];
    /* 0x4954 */ int base;
    /* 0x4958 */ int pad1[1564];
    /* 0x61c8 */ Asset widgets;
    /* 0x61d0 */ int pad2[516];
    /* 0x69e0 */ Asset radar[10];
    /* 0x6a30 */ int pad3[604];
    /* 0x73a0 */ Asset secondary;
} Assets;

extern Assets D_001F0B80;
extern const char D_00245878[], D_00245898[];
extern Map *D_00242BD0;
extern int D_0024145C, D_00242E20;
extern void *guiLinearFreeListArenaCtorNoop_Metropolis(void *arena);
extern void *guiMemoryMapCtor_Metropolis(unsigned char *hud);
extern void func_128BF0(const char *fmt, ...);
extern void assetWaitThenStartAsyncTransfer_Metropolis(void *dst, int source, int count);
extern void guiInitLinearFreeListArena_Metropolis(void *arena, int stride, void *base, int bytes);
extern void *func_11D534(void *addr, int value, int count);
extern void func_1264E0(int value);
extern short assetPumpTransfersUntilIdle_Metropolis(int value);
extern void guiFixupWidgetAnimResources_Metropolis(void *widgets);
extern void guiMemoryMapBindHudResources_Metropolis(void *hud, void *data, void *arena);
extern void *guiGetScratchHeapBase_Metropolis(int bytes);
extern void *uiGetRadarImageProvider_Metropolis(int index);
extern void uiSetRadarImageProviderSource_Metropolis(void *provider, void *src, int value);
extern void *levelGetScratchRenderBufferBase_Metropolis(int bytes);

Map *guiMemoryMapInit_Metropolis(Map *m, int value)
{
    int (*p)[4] = m->blocks;
    int i;
    unsigned int j;

    for (i = 1799; i != -1; i--, p++) {
        (*p)[0] = 0;
        (*p)[1] = 0;
        (*p)[2] = 0;
        (*p)[3] = 0;
    }

    guiLinearFreeListArenaCtorNoop_Metropolis(m->arena);
    guiMemoryMapCtor_Metropolis(m->hud);
    func_128BF0(D_00245878, value);
    D_00242BD0 = m;
    {
        int size = sizeof(Map);
        int ptr = (int)m + size;
        m->next = (void *)((ptr + 3) & ~3);
        m->size = size;
    }

    assetWaitThenStartAsyncTransfer_Metropolis(m->widgets,
        D_001F0B80.widgets.start + D_001F0B80.base, D_001F0B80.widgets.count);
    guiInitLinearFreeListArena_Metropolis(m->arena, 16, m->blocks, 28800);
    m->a = 0;
    m->b = 0;
    m->c = 0;
    m->d = 0;
    m->g = 0;
    m->h = 0;
    m->i = 0;

    func_11D534(m->scratch, 0, 32);
    func_11D534(m->text, 0, 256);
    func_1264E0(0);
    {
        char name[8];

        /* Retail retains the table copy and an empty eight-step loop. */
        __builtin_memcpy(name, D_00245898, 8);
        for (j = 0; j < 8; j++) {}
    }
    __asm__ ("" : : "m"(*D_00245898));
    assetPumpTransfersUntilIdle_Metropolis(1);
    guiFixupWidgetAnimResources_Metropolis(m->widgets);
    guiMemoryMapBindHudResources_Metropolis(m->hud, m, m->arena);

    if (D_001F0B80.radar[D_0024145C % 10].count) {
        void *dst = guiGetScratchHeapBase_Metropolis(D_001F0B80.radar[D_0024145C % 10].count << 11);
        assetWaitThenStartAsyncTransfer_Metropolis(dst,
            D_001F0B80.radar[D_0024145C % 10].start + D_001F0B80.base,
            D_001F0B80.radar[D_0024145C % 10].count);
        uiSetRadarImageProviderSource_Metropolis(uiGetRadarImageProvider_Metropolis(0),
            guiGetScratchHeapBase_Metropolis(0), 0);
    } else {
        uiSetRadarImageProviderSource_Metropolis(uiGetRadarImageProvider_Metropolis(0), 0, 0);
    }

    if (D_00242E20 >= 2) {
        void *dst = levelGetScratchRenderBufferBase_Metropolis(D_001F0B80.secondary.count << 11);
        assetWaitThenStartAsyncTransfer_Metropolis(dst,
            D_001F0B80.secondary.start + D_001F0B80.base, D_001F0B80.secondary.count);
        uiSetRadarImageProviderSource_Metropolis(uiGetRadarImageProvider_Metropolis(1),
            levelGetScratchRenderBufferBase_Metropolis(0), 0);
        uiSetRadarImageProviderSource_Metropolis(uiGetRadarImageProvider_Metropolis(2),
            levelGetScratchRenderBufferBase_Metropolis(0), 0);
    } else {
        uiSetRadarImageProviderSource_Metropolis(uiGetRadarImageProvider_Metropolis(1), 0, 0);
        uiSetRadarImageProviderSource_Metropolis(uiGetRadarImageProvider_Metropolis(2), 0, 0);
    }

    return m;
}
