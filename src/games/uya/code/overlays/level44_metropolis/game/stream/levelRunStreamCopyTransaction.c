typedef void *(*StreamAllocator)(int bytes, int alignment);

extern int D_002405E8;
extern void *D_00249298[2];
extern void *D_00249264;
extern void *D_00249268;
extern void *D_0024926C;
extern void *D_00249260;
extern void *D_00249270;
extern void *D_00249274;
extern void *D_00249278;
extern void *D_0024927C;
extern void *D_00249280;
extern void *D_00249284;
extern void *D_00249288;
extern void *D_0024928C;
extern void *D_00249290;
extern void renderEmitGsDisplayPacket_Metropolis(int, int);
extern void streamCopySetupRuntime_Metropolis(int, int, int);
extern int streamCopyPumpLoop_Metropolis(void *, unsigned char *, int *);
extern void streamCopyTeardownRuntime_Metropolis(void);

int levelRunStreamCopyTransaction_Metropolis(int source, int length, StreamAllocator allocate, int mode, int display)
{
    int i, result;

    D_00249264 = allocate(0x1a0000, 64);
    D_00249268 = allocate(0x4fc80, 64);
    D_0024926C = allocate(0x1010, 64);
    D_00249260 = allocate(20, 64);
    D_00249270 = allocate(0xec800, 64);
    D_00249274 = allocate(0x5000c, 64);
    D_00249278 = allocate(0xc000, 64);
    D_0024927C = allocate(0x80000, 64);
    D_00249280 = allocate(0x4000, 64);
    D_00249284 = allocate(0x3000, 64);
    D_00249288 = allocate(12, 64);
    D_0024928C = allocate(184, 64);
    D_00249290 = allocate(104, 64);

    /* Each field has a separate 128-byte-aligned packet list. */
    for (i = 0; i < 2; ++i)
        D_00249298[i] = allocate(16384, 128);

    renderEmitGsDisplayPacket_Metropolis(display != 0, display != 0);
    streamCopySetupRuntime_Metropolis(source, length, mode);
    result = streamCopyPumpLoop_Metropolis(D_0024928C, D_00249274, D_00249288);
    streamCopyTeardownRuntime_Metropolis();
    D_002405E8 &= ~0x80;
    return result;
}
