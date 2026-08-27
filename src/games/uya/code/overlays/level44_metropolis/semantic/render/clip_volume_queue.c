/* Render clip-volume queue reset, resolve, and flush (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char renderClipVolumeQueue_Metropolis[];                  /* 0x259360 */
extern int renderClipVolumeQueueCount_Metropolis;                         /* 0x2480fc */
extern int g_renderFrameBufferAddresses_Metropolis[2];                    /* 0x249148 */
extern int g_renderFrameBufferIndex_Metropolis;                           /* 0x24915c */
extern void memFill32_Metropolis(void *dst, int value, int bytes);        /* 0x451c90 */
extern void renderApplyScissorRect_Metropolis(
    int left, int top, int right, int bottom, int frameBuffer);           /* 0x459790 */
extern void func_0x001331a0(int a, int b);                                /* 0x1331a0 */

#define CLIP_ENTRY_COUNT        32
#define CLIP_ENTRY_STRIDE       0x30
#define CLIP_RESULT_POINTER     0x10
#define CLIP_DEPTH_THRESHOLD    0x14
#define CLIP_FLAGS              0x1C
#define CLIP_LEFT               0x20
#define CLIP_TOP                0x22
#define CLIP_WIDTH              0x24
#define CLIP_HEIGHT             0x26

/* renderResetClipVolumeQueue  48 bytes / 12 instructions
 * contract : () -> void; zeros all 32 clip records and resets active count
 * confidence: high -- base, exact 0x600-byte fill, count store, and order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
void renderResetClipVolumeQueue_Metropolis(void)
{
    memFill32_Metropolis(renderClipVolumeQueue_Metropolis, 0, 0x600);
    renderClipVolumeQueueCount_Metropolis = 0;
}

/* renderResolveClipVolumeQueueEntry  160 bytes / 40 instructions
 * contract : (samples,index) -> void; writes fraction of low-24-bit samples at/below threshold
 * confidence: high -- unchecked record addressing, signed dimensions, 24-bit mask, unsigned comparison, division, and result pointer are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : zero/negative area still reaches floating division; index/result pointer are unchecked
 *
 * Width and height are signed halfwords. Positive area scans that many words and counts low-24-bit
 * sample values strictly greater than the unsigned threshold. Result is `(area - greater) / area`,
 * the fraction at or below threshold. Nonpositive area skips scanning but still divides by area,
 * producing 0/0 for zero rather than a guarded result.
 */
void renderResolveClipVolumeQueueEntry_Metropolis(
    const unsigned int *samples, int index)
{
    unsigned char *entry = renderClipVolumeQueue_Metropolis +
                           index * CLIP_ENTRY_STRIDE;
    int area = *(short *)(entry + CLIP_WIDTH) * *(short *)(entry + CLIP_HEIGHT);
    int greater = 0;
    int i;

    for (i = 0; i < area; ++i) {
        if ((samples[i] & 0x00FFFFFF) >
            *(unsigned int *)(entry + CLIP_DEPTH_THRESHOLD))
            ++greater;
    }
    **(float **)(entry + CLIP_RESULT_POINTER) =
        (float)(area - greater) / (float)area;
}

/* renderFlushClipVolumeQueue  484 bytes / 121 instructions
 * contract : () -> void; executes flagged clip queries through alternating frame buffers and resolves their samples
 * confidence: high -- fixed reverse scans, hidden framebuffer lane, predecessor chain, buffer toggle, resolution, and flag/count updates are proven
 * matchable: NO -- mechanical retail classes: multiply-accumulate:madd; evidence: `madd` / `madd.s` / `adda.s` — NO
 * risks    : queue count is only a zero gate; all 32 records are scanned and pointers remain unchecked
 *
 * ## THE ACTIVE COUNT DOES NOT BOUND THE SCAN
 *
 * Any nonzero count triggers a reverse scan of all 32 records. Flag bit two entries apply their
 * scissor rect with a hidden fifth framebuffer argument and submit the query. Because every hit
 * replaces the selected index during the descending pass, the first resolve begins at the lowest
 * flagged record. Each iteration rescans all lower records, alternates a pair of framebuffer
 * addresses separated by 0x40000, resolves the current record from the opposite buffer, and follows
 * the lowest flagged predecessor. Flag bit zero consumes the entry by decrementing count and clearing
 * bits zero and two together (`flags &= 0xfffffffa`).
 */
void renderFlushClipVolumeQueue_Metropolis(void)
{
    int buffers[2];
    int current = -1;
    int index;
    int toggle = 0;

    if (renderClipVolumeQueueCount_Metropolis == 0)
        return;

    buffers[0] = g_renderFrameBufferAddresses_Metropolis[
        1 - g_renderFrameBufferIndex_Metropolis];
    buffers[1] = buffers[0] + 0x40000;

    for (index = CLIP_ENTRY_COUNT - 1; index >= 0; --index) {
        unsigned char *entry = renderClipVolumeQueue_Metropolis +
                               index * CLIP_ENTRY_STRIDE;
        if ((*(unsigned int *)(entry + CLIP_FLAGS) & 4) != 0) {
            renderApplyScissorRect_Metropolis(
                *(short *)(entry + CLIP_LEFT), *(short *)(entry + CLIP_TOP),
                *(short *)(entry + CLIP_WIDTH), *(short *)(entry + CLIP_HEIGHT),
                buffers[0]);
            func_0x001331a0(0, 0);
            current = index;
        }
    }

    while (current >= 0) {
        int previous = -1;
        unsigned char *entry;

        toggle = 1 - toggle;
        for (index = current - 1; index >= 0; --index) {
            unsigned char *candidate = renderClipVolumeQueue_Metropolis +
                                       index * CLIP_ENTRY_STRIDE;
            if ((*(unsigned int *)(candidate + CLIP_FLAGS) & 4) != 0) {
                renderApplyScissorRect_Metropolis(
                    *(short *)(candidate + CLIP_LEFT), *(short *)(candidate + CLIP_TOP),
                    *(short *)(candidate + CLIP_WIDTH), *(short *)(candidate + CLIP_HEIGHT),
                    buffers[toggle]);
                previous = index;
            }
        }

        renderResolveClipVolumeQueueEntry_Metropolis(buffers[1 - toggle], current);
        entry = renderClipVolumeQueue_Metropolis + current * CLIP_ENTRY_STRIDE;
        if ((*(unsigned int *)(entry + CLIP_FLAGS) & 1) != 0) {
            --renderClipVolumeQueueCount_Metropolis;
            *(unsigned int *)(entry + CLIP_FLAGS) &= 0xFFFFFFFA;
        }
        if (previous >= 0)
            func_0x001331a0(0, 0);
        current = previous;
    }
}
