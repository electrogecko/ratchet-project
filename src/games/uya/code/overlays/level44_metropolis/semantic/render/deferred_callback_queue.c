/* Deferred render-callback queue helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef void (*DeferredCallback_Metropolis)(void *argument);

extern int renderDeferredCallbackCount_Metropolis;
extern DeferredCallback_Metropolis renderDeferredCallbackFuncs_Metropolis[64];
extern void *renderDeferredCallbackArgs_Metropolis[64];

/* queueDeferredCallback_Metropolis  20 instructions
 * contract : append callback and argument while signed count is below 64
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a corrupted negative count passes the guard and indexes before both arrays
 *
 * ## APPENDS ONE ENTRY TO THE FIXED 64-SLOT DEFERRED CALLBACK QUEUE
 */
void queueDeferredCallback_Metropolis(
    DeferredCallback_Metropolis callback, void *argument)
{
    int index = renderDeferredCallbackCount_Metropolis;

    if (index < 64) {
        renderDeferredCallbackFuncs_Metropolis[index] = callback;
        renderDeferredCallbackArgs_Metropolis[index] = argument;
        renderDeferredCallbackCount_Metropolis = index + 1;
    }
}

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
