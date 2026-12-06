/* shelf-compile-profile: opt_stack */
typedef struct {
    unsigned char pad0[108];
    int f6c;
    unsigned char pad70[6];
    short f76;
    unsigned char pad78[28];
    int f94;
    short f98;
    unsigned char pad9a[4];
    short f9e;
    unsigned char pada0[20];
    int fb4;
} TrackState;

extern TrackState g_assetTransferStateBlock_Metropolis;
extern void memCopy_Metropolis(void *dst, void *src, int size);
extern void memFill32_Metropolis(void *dst, int val, int size);
extern void func_194978(int a0);

int trackPromoteQueuedTransitionSlot_Metropolis(void) {
    if (g_assetTransferStateBlock_Metropolis.f76 != 0) return 0;
    if (g_assetTransferStateBlock_Metropolis.f9e != 3) return 0;
    if (g_assetTransferStateBlock_Metropolis.f94 == 0) return 0;
    memCopy_Metropolis(&g_assetTransferStateBlock_Metropolis.f6c, &g_assetTransferStateBlock_Metropolis.f94, 40);
    memFill32_Metropolis(&g_assetTransferStateBlock_Metropolis.f94, 0, 40);
    g_assetTransferStateBlock_Metropolis.f98 = -1;
    g_assetTransferStateBlock_Metropolis.fb4 = -1;
    func_194978(g_assetTransferStateBlock_Metropolis.f6c);
    g_assetTransferStateBlock_Metropolis.f76 = 4;
    return 1;
}
