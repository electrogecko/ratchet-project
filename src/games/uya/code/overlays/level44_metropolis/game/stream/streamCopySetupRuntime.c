// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DD9E4|D_001DD9EC|D_001DDA10

typedef struct {
    int attr;
    void (*entry)(void *);
    void *stack;
    int size;
    void *gp;
    int priority;
    int reserved[2];
    int option;
} DecodeThread;

extern void *D_00249260, *D_00249268, *D_00249270, *D_00249274, *D_00249278;
extern void *D_00249280, *D_00249284, *D_00249288, *D_0024928C, *D_00249290;
extern unsigned int D_00249264, D_0024926C;
extern void *D_001DD9E4, *D_001DD9EC;
extern int D_001DDA10;
extern char D_00248140;
extern int streamReaderFillCallback_Metropolis();
extern int streamScratchDrainCallback_Metropolis();
extern void streamDecodeThreadEntry_Metropolis(void *);
extern int streamCopyVblankCallback_Metropolis();
extern int streamCopyDmaCallback_Metropolis();
extern void streamRingInit_Metropolis(void *);
extern void func_1431D0(void);
extern int streamReaderInit_Metropolis(void *, void *, int, void *, unsigned int, int, void *, int);
extern void streamScratchInit_Metropolis(void *, void *, int, int);
extern int streamReaderRegisterCallback_Metropolis(void *, int, int, int (*)(), void *);
extern void streamDecodeWorkQueueInit_Metropolis(void *, unsigned int, void *, int);
extern int func_126060(DecodeThread *);
extern int func_1271D0(int, void *);
extern void streamDiscReadStateInit_Metropolis(void *, int, int);
extern void func_13A9D8(int (*)());
extern int func_125F70(int, int (*)(), int);
extern int func_126E38(int);

void streamCopySetupRuntime_Metropolis(int source, int length, int mode)
{
    DecodeThread thread;
    int id;

    /* Configure the DMA controller and acknowledge channel 2. */
    *(volatile unsigned int *)0x1000e000 |= 3;
    *(volatile unsigned int *)0x1000e010 = 4;
    streamRingInit_Metropolis(D_001DD9E4);
    func_1431D0();
    streamReaderInit_Metropolis(D_0024928C, D_00249270, 0xec800, D_001DD9EC, D_0024926C, 256, D_00249284, 512);
    streamScratchInit_Metropolis(D_00249290, D_00249278, 0xc000, 3);
    streamReaderRegisterCallback_Metropolis(D_0024928C, 0, 0, streamReaderFillCallback_Metropolis, D_00249274);
    streamReaderRegisterCallback_Metropolis(D_0024928C, 3, mode, streamScratchDrainCallback_Metropolis, D_00249274);
    /* Use the uncached alias of the output buffer. */
    streamDecodeWorkQueueInit_Metropolis(D_00249260, (D_00249264 & 0xfffffff) | 0x20000000, D_00249268, 2);

    /* The decoder runs with the overlay global pointer and a 16 KiB stack. */
    thread.entry = streamDecodeThreadEntry_Metropolis;
    thread.stack = D_00249280;
    thread.size = 16384;
    thread.priority = 1;
    thread.gp = &D_00248140;
    thread.option = 0;
    id = func_126060(&thread);
    D_001DDA10 = id;
    func_1271D0(id, D_0024928C);
    streamDiscReadStateInit_Metropolis(D_00249288, source, length);
    func_13A9D8(streamCopyVblankCallback_Metropolis);
    *((int *)D_0024928C + 44) = func_125F70(2, streamCopyDmaCallback_Metropolis, 0);
    func_126E38(2);
}
