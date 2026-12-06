/* Stream-copy callback enable and runtime teardown (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int streamCopyPollCallbackMode_Metropolis(int selector);              /* 0x139e08 */
extern void streamRingDestroyNoop_Metropolis(void *ring);                    /* 0x4cd918 */
extern void streamDecodeWorkQueueDestroyNoop_Metropolis(void *queue);        /* 0x4cf248 */
extern void metropolisRecoveredDirectCall_001260b0(int handle);
extern void metropolisRecoveredDirectCall_00126070(int handle);
extern void metropolisRecoveredDirectCall_00126dd0(int channel);
extern void metropolisRecoveredDirectCall_00125f90(int channel, int callbackHandle);
extern void metropolisRecoveredDirectCall_0013a9d8(void *callback);
extern void streamReaderDestroy_Metropolis(void *reader);                    /* 0x4cebe0 */
extern void streamScratchDestroy_Metropolis(void *scratch);                  /* 0x4cc700 */
extern void streamDiscReadStateDestroy_Metropolis(void *state);              /* 0x4cda10 */

extern void *g_streamCopyRing_Metropolis;                                    /* 0x249274 */
extern void *g_streamDecodeWorkQueue_Metropolis;                             /* 0x249260 */
extern void *g_streamDiscReadState_Metropolis;                               /* gp+0x1120 */
extern void *g_streamReader_Metropolis;                                      /* 0x24928c */
extern void *g_streamScratch_Metropolis;                                     /* 0x249290 */
extern int g_streamCopyRuntimeHandle_Metropolis;                             /* gp+0x1160 / 0x2492a0 */
extern volatile int g_streamCopyCallbacksEnabled_Metropolis;                 /* 0x2492a8 */
extern volatile int g_streamCopyCallbackPhase_Metropolis;                    /* 0x2492ac */
extern volatile int g_streamCopyEnableWaitRelease_Metropolis;                /* 0x241520 */

#define STREAM_READER_DMA_CALLBACK_HANDLE 0xB0
#define STREAM_COPY_STATUS (*(volatile unsigned int *)0x1000E000)

/* streamCopyEnableCallbacks  76 bytes / 19 instructions
 * contract : (waitMode) -> void
 * confidence: high -- poll, delay-slot load, loop gates, and ordered global stores are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : poll-helper meaning and release-flag producer remain unnamed
 *
 * ## THE WAIT FLAG IS VOLATILE AND IS READ EVEN ON THE EXITING POLL
 *
 * Every iteration calls the mode poller with zero. Its branch delay slot then loads the release
 * flag at 0x241520 unconditionally; the loop repeats only when the poll result still equals
 * `waitMode` and that volatile flag is zero. Retail finally stores enabled=1 before phase=0.
 */
void streamCopyEnableCallbacks_Metropolis(int waitMode)
{
    int polledMode;
    int release;

    do {
        polledMode = streamCopyPollCallbackMode_Metropolis(0);
        release = g_streamCopyEnableWaitRelease_Metropolis;
    } while (polledMode == waitMode && release == 0);

    g_streamCopyCallbacksEnabled_Metropolis = 1;
    g_streamCopyCallbackPhase_Metropolis = 0;
}

/* streamCopyTeardownRuntime  152 bytes / 38 instructions
 * contract : () -> void
 * confidence: high -- all ten calls and the final MMIO read/modify/write are accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : four platform helpers are kept address-named until their global ABI is established
 *
 * ## THE DEFAULT VBLANK CALLBACK IS RESTORED BEFORE OBJECT DESTRUCTION
 *
 * Teardown preserves a strict subsystem order: ring/queue no-op destructors; two operations on
 * the shared runtime handle; channel-two shutdown and callback removal; restoration of literal
 * callback 0x194f40; reader, scratch, and disc-state destruction; then clearing status bit one.
 * None of the singleton pointers or handles is cleared here.
 */
void streamCopyTeardownRuntime_Metropolis(void)
{
    streamRingDestroyNoop_Metropolis(g_streamCopyRing_Metropolis);
    streamDecodeWorkQueueDestroyNoop_Metropolis(g_streamDecodeWorkQueue_Metropolis);
    metropolisRecoveredDirectCall_001260b0(g_streamCopyRuntimeHandle_Metropolis);
    metropolisRecoveredDirectCall_00126070(g_streamCopyRuntimeHandle_Metropolis);
    metropolisRecoveredDirectCall_00126dd0(2);
    metropolisRecoveredDirectCall_00125f90(
        2, *(int *)((unsigned char *)g_streamReader_Metropolis
            + STREAM_READER_DMA_CALLBACK_HANDLE));
    metropolisRecoveredDirectCall_0013a9d8((void *)0x00194F40);
    streamReaderDestroy_Metropolis(g_streamReader_Metropolis);
    streamScratchDestroy_Metropolis(g_streamScratch_Metropolis);
    streamDiscReadStateDestroy_Metropolis(g_streamDiscReadState_Metropolis);
    STREAM_COPY_STATUS = STREAM_COPY_STATUS & ~2u;
}
