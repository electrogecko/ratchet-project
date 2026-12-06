/* Stream-copy transaction allocation and lifetime wrapper
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef void *(*LevelStreamAllocFn)(int bytes, int alignment);

extern void *g_streamCopyState14_Metropolis;                            /* 0x249260 */
extern void *g_streamCopyWorkspace1A0000_Metropolis;                   /* 0x249264 */
extern void *g_streamCopyWorkspace4FC80_Metropolis;                    /* 0x249268 */
extern void *g_streamCopyWorkspace1010_Metropolis;                     /* 0x24926c */
extern void *g_streamCopyWorkspaceEC800_Metropolis;                    /* 0x249270 */
extern void *g_streamCopyRingBuffer_Metropolis;                        /* 0x249274 */
extern void *g_streamCopyWorkspaceC000_Metropolis;                     /* 0x249278 */
extern void *g_streamCopyWorkspace80000_Metropolis;                    /* 0x24927c */
extern void *g_streamCopyWorkspace4000_Metropolis;                     /* 0x249280 */
extern void *g_streamCopyWorkspace3000_Metropolis;                     /* 0x249284 */
extern void *g_streamCopyDiscReadState_Metropolis;                     /* 0x249288 */
extern void *g_streamCopyReader_Metropolis;                            /* 0x24928c */
extern void *g_streamCopyResetState_Metropolis;                        /* 0x249290 */
extern void *g_streamCopyAlignedWorkspaces_Metropolis[2];              /* 0x249298 */
extern unsigned int g_streamCopyRuntimeFlags_Metropolis;               /* 0x2405e8 */

extern void renderEmitGsDisplayPacket_Metropolis(int enable0, int enable1);
extern void streamCopySetupRuntime_Metropolis(
    void *streamSource, int streamSize, void *callbackArg);
extern int streamCopyPumpLoop_Metropolis(
    void *streamReader, void *ringBuffer, void *discReadState);
extern void streamCopyTeardownRuntime_Metropolis(void);

/* levelRunStreamCopyTransaction  113 instructions
 * contract : (source,size,alloc,callbackArg,emitDisplayPacket) -> result; allocates the fixed stream-copy runtime, optionally emits display state, runs setup/pump/teardown, clears the active flag, and returns the pump result
 * confidence: high -- hidden fifth lane, all fifteen allocation sizes/alignments and destinations, display booleans, pump argument selection, teardown, and final bit clear are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : no allocation is checked and no cleanup/free is performed here; a partial/null allocation set is forwarded directly into setup and the pump
 *
 * Ghidra omitted `$t0`, which independently controls both arguments of the
 * display-packet call. It also obscured stores in allocator-call delay slots;
 * the named globals below preserve the retail allocation order.
 */
int levelRunStreamCopyTransaction_Metropolis(
    void *streamSource, int streamSize, LevelStreamAllocFn alloc,
    void *callbackArg, int emitDisplayPacket)
{
    int result;
    int i;

    g_streamCopyWorkspace1A0000_Metropolis = alloc(0x1A0000, 0x40);
    g_streamCopyWorkspace4FC80_Metropolis = alloc(0x4FC80, 0x40);
    g_streamCopyWorkspace1010_Metropolis = alloc(0x1010, 0x40);
    g_streamCopyState14_Metropolis = alloc(0x14, 0x40);
    g_streamCopyWorkspaceEC800_Metropolis = alloc(0xEC800, 0x40);
    g_streamCopyRingBuffer_Metropolis = alloc(0x5000C, 0x40);
    g_streamCopyWorkspaceC000_Metropolis = alloc(0xC000, 0x40);
    g_streamCopyWorkspace80000_Metropolis = alloc(0x80000, 0x40);
    g_streamCopyWorkspace4000_Metropolis = alloc(0x4000, 0x40);
    g_streamCopyWorkspace3000_Metropolis = alloc(0x3000, 0x40);
    g_streamCopyDiscReadState_Metropolis = alloc(0x0C, 0x40);
    g_streamCopyReader_Metropolis = alloc(0xB8, 0x40);
    g_streamCopyResetState_Metropolis = alloc(0x68, 0x40);
    for (i = 0; i < 2; ++i)
        g_streamCopyAlignedWorkspaces_Metropolis[i] = alloc(0x4000, 0x80);

    renderEmitGsDisplayPacket_Metropolis(
        emitDisplayPacket != 0, emitDisplayPacket != 0);
    streamCopySetupRuntime_Metropolis(streamSource, streamSize, callbackArg);
    result = streamCopyPumpLoop_Metropolis(
        g_streamCopyReader_Metropolis, g_streamCopyRingBuffer_Metropolis,
        g_streamCopyDiscReadState_Metropolis);
    streamCopyTeardownRuntime_Metropolis();
    g_streamCopyRuntimeFlags_Metropolis &= ~0x80u;
    return result;
}
