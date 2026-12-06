/* Stream-copy runtime setup (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct StreamThreadDescriptor {
    int residue00;
    void (*entry)(void *argument);
    void *stack;
    int stackSize;
    void *control;
    int mode;
    int residue18;
    int residue1C;
    int finalWord;
} StreamThreadDescriptor;

extern void streamRingInit_Metropolis(void *ring);                           /* 0x4cd900 */
extern void streamReaderPlatformInitialize_Metropolis(void);                 /* 0x1431d0 */
extern int streamReaderInit_Metropolis(
    void *reader, int baseArg1, int baseArg2,
    void *buffer, unsigned int physicalAddress, unsigned int sectors,
    unsigned int spanTable, unsigned int spanCapacity);                      /* 0x4cea70 */
extern int streamScratchInit_Metropolis(
    void *scratch, void *buffer, int bufferSize, int mode);                  /* 0x4cc668 */
extern int streamReaderRegisterCallback_Metropolis(
    void *reader, int slot, void *callbackArg, void *callback, void *ring);   /* 0x4ceb78 */
extern void streamDecodeWorkQueueInit_Metropolis(
    void *queue, void *dataBase, void *entryBase, int capacity);             /* 0x4cf1f0 */
extern void streamDecodeThreadEntry_Metropolis(void *reader);                /* 0x4cedc0 */
extern int streamThreadCreate_Metropolis(StreamThreadDescriptor *descriptor); /* 0x126060 */
extern void streamThreadStart_Metropolis(int handle, void *argument);        /* 0x1271d0 */
extern void streamDiscReadStateInit_Metropolis(
    void *state, void *streamSource, int streamSize);                        /* 0x4cd9f8 */
extern void streamInstallVblankCallback_Metropolis(void *callback);          /* 0x13a9d8 */
extern int streamInstallDmaCallback_Metropolis(
    int channel, void *callback, void *argument);                            /* 0x125f70 */
extern void streamEnableDmaChannel_Metropolis(int channel);                  /* 0x126e38 */
extern int streamCopyVblankCallback_Metropolis(void);                        /* 0x4cd358 */
extern int streamCopyDmaCallback_Metropolis(void);                           /* 0x4cd548 */
extern int streamReaderFillCallback_Metropolis(void);                        /* 0x4cd5e8 */
extern int streamScratchDrainCallback_Metropolis(void);                      /* 0x4cd700 */

extern void *g_streamDecodeWorkQueue_Metropolis;                             /* 0x249260 */
extern unsigned int g_streamDecodeDataPhysical_Metropolis;                  /* 0x249264 */
extern void *g_streamDecodeEntryStorage_Metropolis;                          /* 0x249268 */
extern unsigned int g_streamReaderPhysicalAddress_Metropolis;               /* 0x24926c */
extern int g_streamReaderBaseArg_Metropolis;                                 /* 0x249270 */
extern void *g_streamCopyRing_Metropolis;                                    /* 0x249274 */
extern void *g_streamScratchBuffer_Metropolis;                               /* 0x249278 */
extern void *g_streamReaderDataBuffer_Metropolis;                            /* 0x24927c */
extern void *g_streamDecodeThreadStack_Metropolis;                           /* 0x249280 */
extern unsigned int g_streamReaderSpanTable_Metropolis;                     /* 0x249284 */
extern void *g_streamDiscReadState_Metropolis;                               /* 0x249288 */
extern unsigned char *g_streamReader_Metropolis;                             /* 0x24928c */
extern void *g_streamScratch_Metropolis;                                     /* 0x249290 */
extern int g_streamCopyRuntimeHandle_Metropolis;                             /* 0x2492a0 */
extern unsigned short g_streamDecodeThreadControl_Metropolis[];             /* 0x248140 */

#define STREAM_READER_DMA_CALLBACK_HANDLE 0xB0
#define STREAM_COPY_STATUS  (*(volatile unsigned int *)0x1000E000)
#define STREAM_COPY_CONTROL (*(volatile unsigned int *)0x1000E010)

/* streamCopySetupRuntime  472 bytes / 118 instructions
 * contract : (streamSource,streamSize,drainCallbackArg) -> void
 * confidence: high -- MMIO, eight-lane reader init, five-lane registrations, thread descriptor, and callback order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : platform helper names describe use here; three descriptor words deliberately retain stack residue
 *
 * ## CALLBACK REGISTRATION HAS FIVE ARGUMENTS, NOT ZERO
 *
 * The wrapper at 0x4ceb78 forwards all live registers. Setup registers slot zero as
 * `{arg=0, fillCallback, ring}` and slot three as `{arg=drainCallbackArg, drainCallback, ring}`.
 * Reader init similarly consumes `$a0..$t3`: its final five ring arguments are data buffer,
 * physical address, 0x100 sectors, span table, and capacity 0x200.
 *
 * The 0x24-byte thread descriptor initializes offsets +4,+8,+0xc,+0x10,+0x14,+0x20 only;
 * words +0,+0x18,+0x1c remain stack residue. Retail starts the thread before initializing disc-read
 * state and installing vblank/DMA callbacks. The returned DMA callback handle is stored at reader
 * +0xb0, then channel two is enabled last.
 */
void streamCopySetupRuntime_Metropolis(
    void *streamSource, int streamSize, void *drainCallbackArg)
{
    StreamThreadDescriptor descriptor;
    int threadHandle;
    int dmaCallbackHandle;

    STREAM_COPY_STATUS |= 3u;
    STREAM_COPY_CONTROL = 4;
    streamRingInit_Metropolis(g_streamCopyRing_Metropolis);
    streamReaderPlatformInitialize_Metropolis();
    streamReaderInit_Metropolis(
        g_streamReader_Metropolis,
        g_streamReaderBaseArg_Metropolis, 0xEC800,
        g_streamReaderDataBuffer_Metropolis,
        g_streamReaderPhysicalAddress_Metropolis, 0x100,
        g_streamReaderSpanTable_Metropolis, 0x200);
    streamScratchInit_Metropolis(
        g_streamScratch_Metropolis,
        g_streamScratchBuffer_Metropolis, 0xC000, 3);

    streamReaderRegisterCallback_Metropolis(
        g_streamReader_Metropolis, 0, 0,
        (void *)streamReaderFillCallback_Metropolis,
        g_streamCopyRing_Metropolis);
    streamReaderRegisterCallback_Metropolis(
        g_streamReader_Metropolis, 3, drainCallbackArg,
        (void *)streamScratchDrainCallback_Metropolis,
        g_streamCopyRing_Metropolis);

    streamDecodeWorkQueueInit_Metropolis(
        g_streamDecodeWorkQueue_Metropolis,
        (void *)((g_streamDecodeDataPhysical_Metropolis & 0x0FFFFFFFu) |
                 0x20000000u),
        g_streamDecodeEntryStorage_Metropolis, 2);

    descriptor.entry = streamDecodeThreadEntry_Metropolis;
    descriptor.stack = g_streamDecodeThreadStack_Metropolis;
    descriptor.stackSize = 0x4000;
    descriptor.control = g_streamDecodeThreadControl_Metropolis;
    descriptor.mode = 1;
    descriptor.finalWord = 0;
    threadHandle = streamThreadCreate_Metropolis(&descriptor);
    g_streamCopyRuntimeHandle_Metropolis = threadHandle;
    streamThreadStart_Metropolis(threadHandle, g_streamReader_Metropolis);

    streamDiscReadStateInit_Metropolis(
        g_streamDiscReadState_Metropolis, streamSource, streamSize);
    streamInstallVblankCallback_Metropolis(
        (void *)streamCopyVblankCallback_Metropolis);
    dmaCallbackHandle = streamInstallDmaCallback_Metropolis(
        2, (void *)streamCopyDmaCallback_Metropolis, 0);
    *(int *)(g_streamReader_Metropolis + STREAM_READER_DMA_CALLBACK_HANDLE) =
        dmaCallbackHandle;
    streamEnableDmaChannel_Metropolis(2);
}
