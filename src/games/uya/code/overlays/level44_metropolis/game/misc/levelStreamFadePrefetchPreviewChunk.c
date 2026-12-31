// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct FadeState
{
    char pad0[0x30];
    int f30;
    char pad34[0x38];
    int f6c;
};

struct WadHeader
{
    char pad0[0x921C];
    int base;
    char pad9220[0x38];
    int entries[1][0x53];
};

extern struct FadeState D_00259180;
extern struct WadHeader D_001F0B80;
extern void assetStartAsyncTransfer_Metropolis(int, int, int);
extern void assetPumpTransfersUntilIdle_Metropolis(int);

int levelStreamFadePrefetchPreviewChunk_Metropolis(int idx)
{
    int dst = D_00259180.f6c;
    int start = D_001F0B80.entries[D_00259180.f30][idx];
    int len = D_001F0B80.entries[D_00259180.f30][idx + 1] - start;
    if (len > 0)
    {
        assetStartAsyncTransfer_Metropolis(dst, start + D_001F0B80.base, len);
        assetPumpTransfersUntilIdle_Metropolis(0);
    }
    return 1;
}
