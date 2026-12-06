/* Moby slot allocation, uid-to-object resolution, world-to-screen projection, GS scissor
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *mobyAllocPVars_Metropolis(int bytes);
extern void mobyInitFromOClass_Metropolis(void *moby, int oClass);
extern void mobyGetLastDynamicClassRecord_Metropolis(void);
extern void memFill32_Metropolis(void *dst, int value, int bytes);
extern void *vaFindPlayerByHandle_Metropolis(int handle);
extern void *vehicleChildFindByHandle_Metropolis(int handle);
extern void *family2ObjectFindByUid_Metropolis(int uid);
extern void matrixInitIdentity4x4_Metropolis(void *m);
extern void matrixMultiply4x4_Metropolis(void *dst, const void *a, const void *b);
extern void vecScale_Metropolis(float k, float *dst, const float *src);
extern void vecTransformByMatrix4_Metropolis(float *dst, const float *src, const void *m);
extern void matchStateFinalizeEndState_Metropolis(void *ctx);
extern void netSendEndPacket_Metropolis(unsigned int a, unsigned int b, long long c,
                                        void *d, short e);   /* 0x14ad08 */

extern unsigned char *mobyDynamicStart_Metropolis;
extern unsigned char *mobyDynamicEnd_Metropolis;
extern int g_effectPhaseClock;        /* 0x2412ac */
extern signed char g_mobyDebugRecord; /* 0x243350 */
extern int g_mobySlotBudget;          /* 0x248500 -- see the note */
extern unsigned char **guberObjectPoolBaseByFamily_Metropolis;
extern int *guberObjectPoolStrideByFamily_Metropolis;
extern unsigned char **guberObjectActiveListByFamily_Metropolis;
extern unsigned int *g_gifPacketCursor;   /* 0x249150 */

#define MOBY_SIZE      0x100
#define MOBY_STATE     0x0020
#define MOBY_COLLCNT   0x0028
#define MOBY_PVAR      0x0068

#define OBJ_UID        0x00
#define OBJ_NEXT       0x04
#define OBJ_LIFECYCLE  0x08

/* vaMobyCreateFunc  73 instructions
 * contract : (int oClass, int pvarSize) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Claims a free slot from the dynamic moby array and initialises it.
 *
 * ## A SLOT IS FREE WHEN ITS STATE IS >= 0xfe *AND* ITS COLLISION STAMP HAS EXPIRED
 *
 * `while (state < 0xfe || clock < moby->collCnt)` keeps scanning. So a deleted moby is not
 * immediately reusable -- `vaMobyDeleteFunc` sets `collCnt = clock + 2`, which reserves the
 * slot for two more ticks. That is what stops a collision result referring to a slot that has
 * already become a different object.
 *
 * ## `0x248500` IS A MOBY-SLOT BUDGET, NOT FREE MEMORY
 *
 * It is decremented once per successful creation, guarded by `if (budget == 0) return`. In
 * `weapon/hit_feedback_and_burst.c` (batch 71) I named the same global `g_freeMemoryKb` and
 * described the effect ladder there as keyed on free memory. It is keyed on **remaining moby
 * slots** -- the thresholds 0xfb / 0xc9 / 0x97 / 100 are slot counts. The mechanism is
 * unchanged; the units were wrong.
 *
 * ## The end-of-array terminator is propagated forward when it is claimed
 *
 * `if (state == 0xff) moby[1].state = 0xff;` -- `0xff` marks the end of the used region, so
 * taking that slot pushes the marker one place along. The scan's bound is the array end, and
 * this keeps the marker meaningful without a separate count.
 *
 * ## A failed pvar allocation only aborts when pvars were actually requested
 *
 * `if (dst == 0) { if (pvarSize != 0) goto fail; }` -- a zero-size request legitimately
 * yields a null pointer and proceeds. Both arms then reload `moby->state`, so the load is
 * emitted twice.
 */
void *vaMobyCreateFunc_Metropolis(int oClass, int pvarSize)
{
    unsigned char *moby;
    void *pvars;
    unsigned char state;

    if (mobyDynamicEnd_Metropolis <= mobyDynamicStart_Metropolis) {
        goto fail;
    }
    moby = mobyDynamicStart_Metropolis;
    state = moby[MOBY_STATE];
    while (state < 0xFE
           || (unsigned int)g_effectPhaseClock < *(unsigned int *)(moby + MOBY_COLLCNT)) {
        if (mobyDynamicEnd_Metropolis <= moby + MOBY_SIZE) {
            goto fail;
        }
        moby += MOBY_SIZE;
        state = moby[MOBY_STATE];
    }

    pvars = 0;
    if (pvarSize != 0) {
        pvars = mobyAllocPVars_Metropolis(pvarSize);
    }
    if (pvars == 0) {
        if (pvarSize != 0) {
            goto fail;
        }
        state = moby[MOBY_STATE];
    } else {
        state = moby[MOBY_STATE];
    }

    if (state == 0xFF) {
        moby[MOBY_SIZE + MOBY_STATE] = 0xFF;
    }
    mobyInitFromOClass_Metropolis(moby, oClass);
    *(void **)(moby + MOBY_PVAR) = pvars;
    if (pvarSize != 0) {
        memFill32_Metropolis(pvars, 0, pvarSize);
    }
    if (g_mobySlotBudget != 0) {
        g_mobySlotBudget--;
    }
    return moby;

fail:
    if (g_mobyDebugRecord != 0) {
        mobyGetLastDynamicClassRecord_Metropolis();
    }
    return 0;
}

/* vaGuberGetObjectByUID  64 instructions
 * contract : (int uid) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THREE FAMILIES ARE SPECIAL-CASED OUT TO THEIR OWN LOOKUPS
 *
 * Family 0 goes to `vaFindPlayerByHandle`, 3 to `vehicleChildFindByHandle`, 2 to
 * `family2ObjectFindByUid`. Only families 1 and 4..15 use the pool-plus-list path. So the
 * generic guber machinery is not actually generic -- three of sixteen families keep their
 * objects somewhere else entirely.
 *
 * ## A LIFECYCLE STATE OF 2 MEANS "DO NOT RETURN THIS"
 *
 * Both the direct pool hit and the list walk reject `lifecycleState == 2`. In the walk the
 * rejection **continues the search** rather than failing, so a second node with the same uid
 * further down the list will be returned. Whether that is intentional or the loop simply
 * shares one advance for both branches, it is what the code does.
 *
 * ## The family nibble is `(uid >> 0x18) & 0xf` -- the third spelling
 *
 * `vaGetMaster` uses `(uid >> 0x16) & 0x3c`, `vaDeleteMaster` and `vaCreateMaster` use this
 * one and `object[3] & 0xf`. Four spellings of one field across the cluster.
 *
 * ## `-1` is rejected before the nibble is even extracted
 *
 * The poison value `vaDeleteMaster` writes. So a freed object's uid cannot accidentally
 * select family 15.
 */
void *vaGuberGetObjectByUID_Metropolis(int uid)
{
    unsigned int family;
    unsigned char *obj;

    if (uid == -1) {
        return 0;
    }
    family = ((unsigned int)uid >> 0x18) & 0xF;

    if (family == 0) {
        return vaFindPlayerByHandle_Metropolis(uid);
    }
    if (family == 3) {
        return vehicleChildFindByHandle_Metropolis(uid);
    }
    if (family == 2) {
        return family2ObjectFindByUid_Metropolis(uid);
    }

    obj = guberObjectPoolBaseByFamily_Metropolis[family]
          + (uid & 0xFFF) * guberObjectPoolStrideByFamily_Metropolis[family];
    if (*(int *)(obj + OBJ_UID) == uid && *(int *)(obj + OBJ_LIFECYCLE) != 2) {
        return obj;
    }

    obj = guberObjectActiveListByFamily_Metropolis[family];
    while (obj != 0) {
        if (*(int *)(obj + OBJ_UID) == uid
            && *(int *)(obj + OBJ_LIFECYCLE) != 2) {
            return obj;
        }
        obj = *(unsigned char **)(obj + OBJ_NEXT);
    }
    return 0;
}

/* vaWorldSpaceToScreenSpace  80 instructions
 * contract : (float *screenOut, const float *world) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE WORLD IS SCALED BY 1024 GOING IN AND THE DEPTH BY 1/1024 COMING OUT
 *
 * `vecScale(1024.0, tmp, world)` and `screenOut[2] = z * 0.0009765625`. The camera offset is
 * likewise `-camera * 1024.0`. So the projection runs in a fixed-point world where one unit
 * is 1024, and only the depth is converted back.
 *
 * ## X AND Y ARE MULTIPLIED BY 16 -- GS SUBPIXEL COORDINATES
 *
 * `(x * invW + centreX) * 16.0`. The GS addresses screen space in 1/16-pixel units, so the
 * output is ready for a primitive register without further conversion.
 *
 * ## The reciprocal is computed once into the `w` slot and reused
 *
 * `fStack_44 = viewportScale / fStack_44` overwrites the transformed `w` in place, and both
 * x and y then multiply by it. One divide, two uses.
 *
 * ## An identity matrix is built and then immediately overwritten in three components
 *
 * `matrixInitIdentity4x4` fills sixteen words and the next three statements replace the
 * translation row. Thirteen of the sixteen stores survive.
 */
void vaWorldSpaceToScreenSpace_Metropolis(float *screenOut, const float *world)
{
    unsigned char view[48];
    float *translate;
    unsigned char clip[64];
    float scaled[4];
    float projected[4];
    float invW;

    matrixInitIdentity4x4_Metropolis(view);
    translate = (float *)(view + 0x30);
    translate[0] = -(*(float *)0x249FC0) * 1024.0f;
    translate[1] = -(*(float *)0x249FC4) * 1024.0f;
    translate[2] = -(*(float *)0x249FC8) * 1024.0f;

    matrixMultiply4x4_Metropolis(clip, (const void *)0x249EC0, view);

    vecScale_Metropolis(1024.0f, scaled, world);
    scaled[3] = 1.0f;
    vecTransformByMatrix4_Metropolis(projected, scaled, clip);

    invW = *(float *)0x259BA0 / projected[3];
    screenOut[2] = projected[2] * 0.0009765625f;
    screenOut[1] = (projected[1] * invW + *(float *)0x259B24) * 16.0f;
    screenOut[0] = (projected[0] * invW + *(float *)0x259B20) * 16.0f;
}

/* vaSetScissor  69 instructions
 * contract : (long long x0, long long x1, long long y0, long long y1) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Emits a GIF packet setting GS register `0x40` (SCISSOR_1), clamped to the framebuffer.
 *
 * ## THE FOUR CLAMPS ARE ASYMMETRIC: LOWER BOUNDS AT 0, UPPER AT SIZE-1
 *
 * `x0` and `y0` are clamped up to 0 with `if (-1 < v) keep`, while `x1` and `y1` are clamped
 * *down* to `screenW - 1` / `screenH - 1`. Nothing rejects an inverted rectangle, so `x1 < x0`
 * is passed to the GS as written.
 *
 * ## The packet body is the same twelve words as `vaVU0_addGSRegister`
 *
 * Identical tags and A+D descriptor; only the register id (`0x40` rather than a parameter)
 * and the assembled value differ. The two functions share the `0x249150` cursor and neither
 * bounds it.
 *
 * ## The four clamps are interleaved with the packet stores
 *
 * The comparisons and the header writes alternate in the emitted order rather than being
 * grouped. Reordering them into "clamp, then emit" changes the schedule.
 */
void vaSetScissor_Metropolis(long long x0, long long x1, long long y0, long long y1)
{
    unsigned int *p = g_gifPacketCursor;
    short width = *(short *)0x228850;
    short height = *(short *)0x228852;
    unsigned long long lo;
    long long hi;
    long long top;
    long long bottom;

    p[0] = 0x10000002;
    hi = (long long)(width - 1);
    if (x1 <= width - 1) {
        hi = x1;
    }
    p[1] = 0;
    lo = 0;
    if (x0 >= 0) {
        lo = (unsigned long long)x0;
    }
    p[2] = 0;
    top = 0;
    if (y0 >= 0) {
        top = y0;
    }
    bottom = (long long)(height - 1);
    if (y1 <= height - 1) {
        bottom = y1;
    }
    p[3] = 0x50000002;
    p[4] = 0x8001;
    p[5] = 0x10000000;
    p[6] = 0x0E;
    p[7] = 0;
    *(unsigned long long *)(p + 8) =
        lo | ((unsigned long long)hi << 0x10) | ((unsigned long long)top << 0x20)
        | ((unsigned long long)bottom << 0x30);
    p[10] = 0x40;
    p[11] = 0;
    g_gifPacketCursor = p + 12;
}

/* vaGameEndFunc  36 instructions
 * contract : (void *ctx) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the packet sender at `0x14ad08` is outside the overlay's symbol table
 *
 * ## TWO NESTED GLOBAL GATES, AND ONLY THE OUTER ONE GUARDS THE FINALISE
 *
 * `if (g_endEnabled) { if (g_endAlreadySent == 0) sendPacket(...); finalise(ctx); }` -- so a
 * second call still finalises but does not resend. The inner flag is not written here, so
 * something else clears it.
 *
 * ## The packet's first argument ORs in bit 6
 *
 * `DAT_001a6624 | 0x40` -- a stored flag word with one bit forced on at the call site rather
 * than at the store.
 *
 * ## A `-1` is passed as a full 64-bit immediate
 *
 * `0xffffffffffffffff` in the third parameter, which is why the callee's signature is
 * `long long` there and not `int`.
 */
void vaGameEndFunc_Metropolis(void *ctx)
{
    if (*(signed char *)0x1A5FB8 == 0) {
        return;
    }
    if (*(int *)0x1A5FC0 == 0) {
        netSendEndPacket_Metropolis(*(unsigned int *)0x1A6624 | 0x40,
                                    *(unsigned int *)0x1A5E54, -1LL,
                                    *(void **)0x24073C,
                                    *(short *)(*(unsigned char **)0x34F4F0 + 0x0C));
    }
    matchStateFinalizeEndState_Metropolis(ctx);
}
