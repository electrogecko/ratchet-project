/* shelf-compile-profile: g8_opt_stack_ps2eeas */

/* Render callback queue insertion and phase runners (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef void (*RenderCallback)(void *arg);


extern int renderPreWorldGifCallbackCount_Metropolis;
                    /* 0x248090 */
extern RenderCallback renderPreWorldGifCallbackFuncs_Metropolis[64];
     /* 0x25ac80 */
extern void *renderPreWorldGifCallbackArgs_Metropolis[64];
               /* 0x25ad80 */
extern int renderPostWorldGifCallbackCount_Metropolis;
                   /* 0x248094 */
extern RenderCallback renderPostWorldGifCallbackFuncs_Metropolis[64];
    /* 0x25ae80 */
extern void *renderPostWorldGifCallbackArgs_Metropolis[64];
              /* 0x25af80 */
extern int renderRegisteredDrawRoutineCount_Metropolis;
                  /* 0x24808c */
extern RenderCallback renderRegisteredDrawRoutineFuncs_Metropolis[64];
   /* 0x25aa80 */
extern void *renderRegisteredDrawRoutineMobys_Metropolis[64];
            /* 0x25ab80 */
extern int renderScreenSpriteCallbackCount_Metropolis;
                   /* 0x2480b8 */
extern RenderCallback renderScreenSpriteCallbackFuncs_Metropolis[4];
     /* 0x248098 */
extern void *renderScreenSpriteCallbackArgs_Metropolis[4];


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