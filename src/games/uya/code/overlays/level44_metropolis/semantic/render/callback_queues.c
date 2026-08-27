/* Render callback queue insertion and phase runners (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef void (*RenderCallback)(void *arg);

extern int renderPreWorldGifCallbackCount_Metropolis;                    /* 0x248090 */
extern RenderCallback renderPreWorldGifCallbackFuncs_Metropolis[64];     /* 0x25ac80 */
extern void *renderPreWorldGifCallbackArgs_Metropolis[64];               /* 0x25ad80 */
extern int renderPostWorldGifCallbackCount_Metropolis;                   /* 0x248094 */
extern RenderCallback renderPostWorldGifCallbackFuncs_Metropolis[64];    /* 0x25ae80 */
extern void *renderPostWorldGifCallbackArgs_Metropolis[64];              /* 0x25af80 */
extern int renderRegisteredDrawRoutineCount_Metropolis;                  /* 0x24808c */
extern RenderCallback renderRegisteredDrawRoutineFuncs_Metropolis[64];   /* 0x25aa80 */
extern void *renderRegisteredDrawRoutineMobys_Metropolis[64];            /* 0x25ab80 */
extern int renderScreenSpriteCallbackCount_Metropolis;                   /* 0x2480b8 */
extern RenderCallback renderScreenSpriteCallbackFuncs_Metropolis[4];     /* 0x248098 */
extern void *renderScreenSpriteCallbackArgs_Metropolis[4];               /* 0x2480a8 */

/* renderQueuePreWorldGifCallback  80 bytes / 20 instructions
 * contract : (callback,arg) -> void; appends to the 64-slot pre-world queue when count < 64
 * confidence: high -- signed bound, array bases, store order, and count publication are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative counts pass the signed bound and address storage before both arrays
 *
 * The callback and argument are stored before the incremented count is published. There is no
 * lower-bound or null-callback check: a corrupted negative count writes before both arrays, while
 * count 64 or greater silently drops the request.
 */
void renderQueuePreWorldGifCallback_Metropolis(
    RenderCallback callback, void *arg)
{
    int index = renderPreWorldGifCallbackCount_Metropolis;

    if (index < 64) {
        renderPreWorldGifCallbackFuncs_Metropolis[index] = callback;
        renderPreWorldGifCallbackArgs_Metropolis[index] = arg;
        renderPreWorldGifCallbackCount_Metropolis = index + 1;
    }
}

/* renderRunPreWorldGifCallbacks  120 bytes / 30 instructions
 * contract : () -> void; invokes each pre-world callback with its paired argument
 * confidence: high -- positive-count gate, pointer walks, indirect ABI, live reload, and branch-likely preload are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callbacks and the mutable count are trusted; the runner neither clamps nor clears the queue
 *
 * ## CALLBACKS CONTROL THE REMAINDER OF THE SAME PASS
 *
 * The count is reloaded after every callback (`lw $2,-32624($2)`), rather than snapshotted.
 * Appending can extend this run, while lowering the count truncates it. A count above 64 walks
 * beyond both arrays. The runner leaves the count and entries intact when it returns.
 */
void renderRunPreWorldGifCallbacks_Metropolis(void)
{
    int i;

    for (i = 0; i < renderPreWorldGifCallbackCount_Metropolis; ++i)
        renderPreWorldGifCallbackFuncs_Metropolis[i](
            renderPreWorldGifCallbackArgs_Metropolis[i]);
}

/* renderRunPostWorldGifCallbacks  120 bytes / 30 instructions
 * contract : () -> void; invokes each post-world callback with its paired argument
 * confidence: high -- positive-count gate, exact array bases, indirect ABI, and live count reload are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callbacks and the mutable count are trusted; no enqueue wrapper is present in this local family
 *
 * This is structurally identical to the pre-world runner. It reloads the shared count after every
 * callback, so callback-side additions or reductions affect the current pass, and it does not clear
 * the queue afterward.
 */
void renderRunPostWorldGifCallbacks_Metropolis(void)
{
    int i;

    for (i = 0; i < renderPostWorldGifCallbackCount_Metropolis; ++i)
        renderPostWorldGifCallbackFuncs_Metropolis[i](
            renderPostWorldGifCallbackArgs_Metropolis[i]);
}

/* renderRunRegisteredDrawRoutines  120 bytes / 30 instructions
 * contract : () -> void; invokes each registered draw routine with its associated moby
 * confidence: high -- count address, function/moby arrays, indirect call, and live count reload are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the runner has no capacity clamp, null check, snapshot, or reset
 *
 * The registration wrapper is the adjacent `vaRegisterDrawFunction_Metropolis`; this runner uses
 * the same mutable-count semantics as the GIF queues. A draw routine can therefore register work
 * that executes later in this same traversal, up to the normal 64-slot insertion limit.
 */
void renderRunRegisteredDrawRoutines_Metropolis(void)
{
    int i;

    for (i = 0; i < renderRegisteredDrawRoutineCount_Metropolis; ++i)
        renderRegisteredDrawRoutineFuncs_Metropolis[i](
            renderRegisteredDrawRoutineMobys_Metropolis[i]);
}

/* renderQueueScreenSpriteCallback  80 bytes / 20 instructions
 * contract : (callback,arg) -> void; appends to the four-slot screen-sprite queue when count < 4
 * confidence: high -- signed bound, compact array bases, store order, and count publication are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a negative count passes and writes before the compact callback/argument arrays
 *
 * Full queues silently drop new callbacks. As in the pre-world queue, the function pointer is
 * stored first, then the argument, and only then the incremented count.
 */
void renderQueueScreenSpriteCallback_Metropolis(
    RenderCallback callback, void *arg)
{
    int index = renderScreenSpriteCallbackCount_Metropolis;

    if (index < 4) {
        renderScreenSpriteCallbackFuncs_Metropolis[index] = callback;
        renderScreenSpriteCallbackArgs_Metropolis[index] = arg;
        renderScreenSpriteCallbackCount_Metropolis = index + 1;
    }
}

/* renderRunScreenSpriteCallbacks  120 bytes / 30 instructions
 * contract : () -> void; invokes each queued screen-sprite callback with its argument
 * confidence: high -- positive-count gate, exact four-slot array bases, indirect ABI, and live reload are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a corrupted count above four overruns both arrays; callback pointers are unchecked
 *
 * The four-slot capacity exists only in the enqueue path. The runner compares against the live
 * global after every callback and never clamps or clears it, so callback-side mutation immediately
 * changes this pass just as it does for the three 64-slot runners.
 */
void renderRunScreenSpriteCallbacks_Metropolis(void)
{
    int i;

    for (i = 0; i < renderScreenSpriteCallbackCount_Metropolis; ++i)
        renderScreenSpriteCallbackFuncs_Metropolis[i](
            renderScreenSpriteCallbackArgs_Metropolis[i]);
}
