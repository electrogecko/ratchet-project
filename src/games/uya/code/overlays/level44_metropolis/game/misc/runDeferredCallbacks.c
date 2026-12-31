/* shelf-compile-profile: g8_opt_stack_nosched1_ps2eeas */

/* Deferred render-callback queue helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef void (*DeferredCallback_Metropolis)(void *argument);


extern int renderDeferredCallbackCount_Metropolis;

extern DeferredCallback_Metropolis renderDeferredCallbackFuncs_Metropolis[64];

extern void *renderDeferredCallbackArgs_Metropolis[64];


/* runDeferredCallbacks_Metropolis  30 instructions
 * contract : invoke queued callbacks in order while rereading the live count
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : count is not reset; callbacks appended during execution join the same drain
 *
 * ## RUNS THE LIVE DEFERRED QUEUE WITHOUT CLEARING IT AFTERWARD
 */
void runDeferredCallbacks_Metropolis(void)
{
    int index = 0;

    while (index < renderDeferredCallbackCount_Metropolis) {
        DeferredCallback_Metropolis callback =
            renderDeferredCallbackFuncs_Metropolis[index];
        void *argument = renderDeferredCallbackArgs_Metropolis[index];
        ++index;
        callback(argument);
    }
}