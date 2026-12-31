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