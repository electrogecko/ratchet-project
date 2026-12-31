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