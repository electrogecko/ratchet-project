/* Moby deferred packet and overlay flushing (Task 13, semantic reconstruction --
 * not linked).
 *
 * Both functions build DMA tag chains in main memory. They are reconstructable
 * despite the subject: nothing here writes a DMA *register*, only tag words into a
 * buffer, and ordinary stores are what C expresses. The decline category covers
 * hardware access and COP2, not the act of assembling a chain.
 *
 * ## The cursor global is re-read before almost every store
 *
 * `0x249150` is loaded fresh ahead of each tag write rather than kept in a
 * register, dozens of times. Nothing inside these functions can change it between
 * loads, so the reloads are not defensive -- they are what a macro like
 * `*DMA_CURSOR = x` expands to when written out repeatedly.
 *
 * Reproduced as repeated reads. Caching it in a local is the obvious cleanup, gives
 * identical behaviour here, and would diverge the moment anything else touched the
 * cursor -- which is exactly the property a later reader cannot check locally.
 *
 * ## A third instance of write-one-read-another
 *
 * These also advance `%gp_rel 0x1dd8c0` alongside `0x249150`, updating both from
 * the same value. That is the third distinct place this project has seen an
 * absolute global paired with a gp-relative one, after
 * mobyRefreshReusableDynamicSlotCount and mobyRegisterClassRecord. Three instances
 * makes it a convention. What it is for is still unknown.
 */
#include "uya_overlay_types.h"

extern void memCopyBlock16_Metropolis(void *dst, const void *src, int bytes);
extern void gfxBuildOverlayShapePacketList_Metropolis(void *list, void *arg);
extern void gfxDrawOverlayShapePacketList_Metropolis(void *list);

extern unsigned char g_mobyDeferredListBase[];   /* 0x28f920 */
extern unsigned char *g_mobyDeferredListEnd;     /* 0x248628 */
extern unsigned char *g_dmaCursor;               /* 0x249150 */
extern unsigned char *g_dmaCursorShadow;         /* %gp_rel 0x1dd8c0 */
extern unsigned char *g_mobyOverlayChainHead;    /* 0x248624 */
extern int g_mobyOverlayEnabled;                 /* 0x248620 */
extern unsigned char g_mobyJointTemplate[];      /* 0x3b6e80 */
extern unsigned char g_mobyPacketPrologue[];     /* 0x244730 */
extern void *g_mobyOverlayShapeList;             /* %gp_rel 0x1dc964 */
extern void *g_mobyOverlayShapeArg;              /* 0x242aa4 */

/* DMA and VIF tag constants, reproduced bare. 0x20000000 is a DMA tag; 0x11000000,
 * 0x30000003 and 0x50000003 are the VIF words that accompany them. Naming them
 * would require the DMA documentation this reconstruction does not consult. */
#define DMATAG_NEXT   0x20000000u
#define DMATAG_END    0x10000000u
#define VIF_FLUSH     0x11000000u
#define VIF_UNPACK_A  0x30000003u
#define VIF_UNPACK_B  0x50000003u

/* mobyRenderFlushDeferredPacketList  ~120 instructions
 * contract : (void) -> void
 * confidence: high on structure; the tag semantics are not interpreted
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the packet layout is read through several levels of indirection with
 *            constants that are not explained here -- +0x0b's nibbles multiply to a
 *            byte count, +0x20 is a base that is then walked backwards, and the
 *            per-joint copy is a fixed 0x70 bytes. Reproduced positionally.
 *
 * Walks the deferred packet list, and for each entry emits a joint chain followed
 * by a two-tag epilogue.
 *
 * The inner joint loop reads a halfword index per joint, copies a 0x70-byte
 * template, patches the index into +0x24 and a stride-advanced pointer into +0x64.
 * The stride comes from the low nibble of +0x0b shifted left 10, i.e. 1 KB units.
 *
 * The list is empty exactly when its end pointer equals its base, tested before
 * anything -- the same emptiness-by-pointer idiom the moby pool and the render
 * pass both use.
 */
void mobyRenderFlushDeferredPacketList_Metropolis(void)
{
    unsigned char *entry;
    unsigned char *chainStart;

    if (g_mobyDeferredListEnd == g_mobyDeferredListBase) {
        return;
    }

    chainStart = g_dmaCursor;
    g_dmaCursorShadow = chainStart + 0x10;

    for (entry = g_mobyDeferredListBase;
         entry < g_mobyDeferredListEnd;
         entry += 8) {
        unsigned char *packet = *(unsigned char **)entry;
        unsigned int word = *(unsigned int *)(entry + 4);
        unsigned int lowNibble = word & 0xF;
        Moby *m = (Moby *)(word & 0xFFFFFFF0u);
        unsigned char *cls;
        unsigned char *joints;
        unsigned char *dst;
        int count;
        int stride;

        *(unsigned int *)packet = DMATAG_NEXT;
        *(unsigned int *)(packet + 0x0C) = VIF_FLUSH;
        *(unsigned char **)(packet + 0x04) = g_dmaCursor;

        cls = (unsigned char *)m->pClass;
        count = cls[0x0B] >> 4;
        stride = cls[0x0B] & 0xF;

        joints = *(unsigned char **)(cls + 0x20)
               - ((unsigned int)(stride * count) << 10) - 0x10;

        if (count != 0) {
            dst = joints + ((unsigned int)lowNibble << 10) + 0x10;

            while (count-- != 0) {
                short index = *(short *)joints;

                joints += 2;
                memCopyBlock16_Metropolis(g_dmaCursor, g_mobyJointTemplate, 0x70);
                *(short *)(g_dmaCursor + 0x24) = index;
                *(unsigned char **)(g_dmaCursor + 0x64) = dst;
                dst += (unsigned int)stride << 10;
                g_dmaCursorShadow = g_dmaCursor + 0x70;
            }
        }

        *(unsigned int *)g_dmaCursor = VIF_UNPACK_A;
        *(unsigned char **)(g_dmaCursor + 0x04) = g_mobyPacketPrologue;
        *(unsigned int *)(g_dmaCursor + 0x08) = 0;
        *(unsigned int *)(g_dmaCursor + 0x0C) = VIF_UNPACK_B;

        {
            unsigned char *tag = g_dmaCursor;

            g_dmaCursor = tag + 0x10;
            *(unsigned int *)(tag + 0x10) = DMATAG_NEXT;
        }
        *(unsigned char **)(g_dmaCursor + 0x04) = packet + 0x10;
        *(unsigned int *)(g_dmaCursor + 0x08) = 0;
        *(unsigned int *)(g_dmaCursor + 0x0C) = 0;
        g_dmaCursorShadow = g_dmaCursor + 0x10;
    }

    *(unsigned int *)chainStart = DMATAG_NEXT;
    *(unsigned int *)(chainStart + 0x0C) = 0;
    *(unsigned char **)(chainStart + 0x04) = g_dmaCursor;
    *(unsigned int *)(chainStart + 0x08) = 0;
}

/* mobyRenderFlushOverlayShapeList  ~70 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : when overlays are disabled it writes a **terminating** tag
 *            (0x10000000) with three zero words and returns, rather than skipping.
 *            So the chain is always well-formed -- an empty overlay section is an
 *            explicit end tag, not an absent one. Returning early without writing
 *            it would leave the previous frame's tag in place.
 * note     : the enabled path brackets the build with two DMATAG_NEXT tags, calling
 *            gfxBuildOverlayShapePacketList and then gfxDrawOverlayShapePacketList
 *            on the same list. Build and draw are separate calls over one list, so
 *            the list is fully assembled before any of it is drawn.
 */
void mobyRenderFlushOverlayShapeList_Metropolis(void)
{
    unsigned char *head;

    if (g_mobyOverlayEnabled == 0) {
        *(unsigned int *)g_mobyOverlayChainHead = DMATAG_END;
        *(unsigned int *)(g_mobyOverlayChainHead + 0x04) = 0;
        *(unsigned int *)(g_mobyOverlayChainHead + 0x08) = 0;
        *(unsigned int *)(g_mobyOverlayChainHead + 0x0C) = 0;
        return;
    }

    head = g_dmaCursor;
    g_dmaCursor = head + 0x10;

    *(unsigned int *)g_mobyOverlayChainHead = DMATAG_NEXT;
    *(unsigned char **)(g_mobyOverlayChainHead + 0x04) = g_dmaCursor;
    *(unsigned int *)(g_mobyOverlayChainHead + 0x08) = 0;
    *(unsigned int *)(g_mobyOverlayChainHead + 0x0C) = 0;

    gfxBuildOverlayShapePacketList_Metropolis(g_mobyOverlayShapeList,
                                              g_mobyOverlayShapeArg);
    gfxDrawOverlayShapePacketList_Metropolis(g_mobyOverlayShapeList);

    *(unsigned int *)g_dmaCursor = DMATAG_NEXT;
    *(unsigned char **)(g_dmaCursor + 0x04) = g_mobyOverlayChainHead + 0x10;
    *(unsigned int *)(g_dmaCursor + 0x08) = 0;
    *(unsigned int *)(g_dmaCursor + 0x0C) = 0;
    g_dmaCursor += 0x10;

    *(unsigned int *)head = DMATAG_NEXT;
    *(unsigned int *)(head + 0x0C) = 0;
    *(unsigned char **)(head + 0x04) = g_dmaCursor;
    *(unsigned int *)(head + 0x08) = 0;
}

extern void **vaGetMobyFunctionsByOClass_Metropolis(int oClass);

/* mobyCallOClassHelper18  22 instructions
 * contract : (int oClass, int arg) -> void *, null when the class has no helper
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the helper is called with a pointer to the caller's own stack frame as
 *            its third argument -- 0x30 bytes of scratch that this function never
 *            reads afterwards. So the helper writes into a buffer whose contents are
 *            discarded, and only its return value matters here.
 * note     : two separate null checks with the same result. Retail reaches them by
 *            different paths, one branch-likely, which is why the returned zero
 *            appears twice.
 */
void *mobyCallOClassHelper18_Metropolis(int oClass, int arg)
{
    void **funcs = vaGetMobyFunctionsByOClass_Metropolis(oClass);
    void *(*helper)(int, int, void *);
    unsigned char scratch[0x30];

    if (funcs == 0) {
        return 0;
    }
    helper = (void *(*)(int, int, void *))funcs[0x18 / 4];
    if (helper == 0) {
        return 0;
    }
    return helper(oClass, arg, scratch);
}
