/* Moby render pass orchestration (Task 13, semantic reconstruction -- not linked).
 *
 * All three are plain call sequences over globals. Despite the names, none of them
 * touches a VU register -- the same lesson the VuScratchPoseBuffer trio taught, and
 * the reason they are reconstructed rather than declined.
 *
 * ## The scratchpad regions overlap
 *
 * `mobyRenderUploadVuConstants` copies 0x800 bytes to 0x70003800, i.e.
 * 0x70003800..0x70004000 -- the top 2 KB of EE scratchpad, ending exactly at its
 * limit. `mobyRenderClearVuScratchPoseBuffer` fills 0x70003a00..0x70003dc0.
 *
 * The second region sits **entirely inside** the first. So the pose buffer and the
 * VU constant block are the same memory at different times, and the order in
 * mobyRenderDrawAll matters: it clears the pose buffer first, and the constants
 * upload later in FlushPass overwrites all of it.
 *
 * Recorded because it looks like a bug from either function alone. Neither
 * mentions the other, and a reader who assumed two distinct buffers would conclude
 * one of them was corrupting the other.
 */

extern void mobyRenderBeginPass_Metropolis(void);
extern void mobyRenderClearVuScratchPoseBuffer_Metropolis(void);
extern void mobyRenderEmitWorldStateChain_Metropolis(void);
extern void mobyRenderFlushOverlayShapeList_Metropolis(void);
extern void mobyRenderFlushDeferredPacketList_Metropolis(void);
extern void memCopyBlock16_Metropolis(void *dst, const void *src, int bytes);
extern int mobyRenderDrawRangeCore_Metropolis(void *poolStart, int carry,
                                              int limit, int mode);
extern void func_1264E0(int arg);
extern void func_00472860(void *a, int b);

extern void *g_mobyPoolStart;              /* 0x2485dc */
extern int g_mobyRenderModeLatch;          /* 0x248614 -- consumed, see below */
extern int g_mobyRenderOverlayPending;     /* 0x248624 */
extern void *g_mobyRenderOverlayListEnd;   /* 0x248628 */
extern void *g_mobyRenderDeferredListEnd;  /* %gp_rel 0x1dcd98 */
extern int g_mobyRenderDrawCarry;          /* %gp_rel 0x1dcd48 */
extern int g_mobyRenderVuArg;              /* %gp_rel 0x1dc968 */
extern void *g_mobyRenderVuConstants;      /* 0x2481f0 */
extern unsigned char g_mobyRenderVuConstantSource[0x800];   /* 0x39ef60 */
extern unsigned char g_mobyRenderDeferredPacketList[];      /* 0x28f920 */

#define SPR_VU_CONSTANTS ((void *)0x70003800)
#define SPR_VU_BYTES     0x800

/* mobyRenderDrawAll  23 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the mode latch at 0x248614 is CONSUMED -- read, and cleared to zero if
 *            it was set, which also changes the mode argument from 1 to 3. So the
 *            elevated mode applies to exactly one pass. A reconstruction that only
 *            read the flag would repeat mode 3 every frame.
 * note     : the carry value is a genuine round trip: the previous frame's result
 *            is passed in and the new result stored back, in the delay slot of the
 *            FlushPass call.
 */
void mobyRenderDrawAll_Metropolis(void)
{
    int mode = 1;

    mobyRenderBeginPass_Metropolis();
    mobyRenderClearVuScratchPoseBuffer_Metropolis();

    if (g_mobyRenderModeLatch != 0) {
        g_mobyRenderModeLatch = 0;
        mode = 3;
    }

    g_mobyRenderDrawCarry = mobyRenderDrawRangeCore_Metropolis(
        g_mobyPoolStart, g_mobyRenderDrawCarry, -1, mode);

    mobyRenderFlushPass_Metropolis();
}

/* mobyRenderUploadVuConstants  17 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : this is a DMA-adjacent function that is nonetheless plain C -- it
 *            stages 2 KB into scratchpad and hands a pointer to a helper. The
 *            actual transfer, if any, happens inside func_00472860, which is not
 *            reconstructed here.
 */
void mobyRenderUploadVuConstants_Metropolis(void)
{
    func_1264E0(0);
    memCopyBlock16_Metropolis(SPR_VU_CONSTANTS, g_mobyRenderVuConstantSource,
                              SPR_VU_BYTES);
    func_00472860(g_mobyRenderVuConstants, g_mobyRenderVuArg);
}

/* mobyRenderFlushPass  24 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the deferred-packet flush is gated on a POINTER comparison -- the
 *            list's end pointer being above its base, i.e. "has anything been
 *            appended". The same emptiness-by-pointer idiom the moby pool uses.
 * note     : which end pointer is compared depends on the overlay branch. When the
 *            overlay list was flushed, the value re-read from 0x248628 replaces the
 *            gp-relative one loaded before the branch. Preserved, because the two
 *            sources are different globals and collapsing them would silently pick
 *            one.
 */
void mobyRenderFlushPass_Metropolis(void)
{
    void *listEnd = g_mobyRenderDeferredListEnd;

    mobyRenderEmitWorldStateChain_Metropolis();
    mobyRenderUploadVuConstants_Metropolis();

    if (g_mobyRenderOverlayPending != 0) {
        mobyRenderFlushOverlayShapeList_Metropolis();
        listEnd = g_mobyRenderOverlayListEnd;
    }

    if ((unsigned char *)g_mobyRenderDeferredPacketList < (unsigned char *)listEnd) {
        mobyRenderFlushDeferredPacketList_Metropolis();
    }
}
