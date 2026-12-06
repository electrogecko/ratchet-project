/* Scanner-blind object callback stubs (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

/* attachedMobyPlayerIndexedEffectUpdateNoOp_Metropolis  2 instructions
 * contract : update callback arguments ignored -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void attachedMobyPlayerIndexedEffectUpdateNoOp_Metropolis(void) { }

/* attachedMobyPlayerIndexedEffectMasterCallbackNoOp_Metropolis  2 instructions
 * contract : master callback arguments ignored -> zero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int attachedMobyPlayerIndexedEffectMasterCallbackNoOp_Metropolis(void) { return 0; }

/* attachedMobyPlayerIndexedEffectGetStateBlockNone_Metropolis  2 instructions
 * contract : state-block callback arguments ignored -> null
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void *attachedMobyPlayerIndexedEffectGetStateBlockNone_Metropolis(void) { return 0; }

/* oClass1935FunctionSlot08NoOp_Metropolis  2 instructions
 * contract : function-map slot -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void oClass1935FunctionSlot08NoOp_Metropolis(void) { }

/* oClass1935MasterCallbackNoOp_Metropolis  2 instructions
 * contract : master callback arguments ignored -> zero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int oClass1935MasterCallbackNoOp_Metropolis(void) { return 0; }

/* oClass1935GetNetworkStateBlockNone_Metropolis  4 instructions
 * contract : (object, ptrOut, sizeOut) -> zero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Retail clears size before pointer and returns zero.
 */
int oClass1935GetNetworkStateBlockNone_Metropolis(
    void *object, int *ptrOut, int *sizeOut)
{
    (void)object;
    *sizeOut = 0;
    *ptrOut = 0;
    return 0;
}

/* teamControlFunctionSlot08Noop_Metropolis  2 instructions
 * contract : function-map slot -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void teamControlFunctionSlot08Noop_Metropolis(void) { }

/* teamDamageObjectiveGetNetworkStateBlockNoop_Metropolis  2 instructions
 * contract : state-block callback arguments ignored -> null
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void *teamDamageObjectiveGetNetworkStateBlockNoop_Metropolis(void) { return 0; }

/* teamDamageObjectiveDeferredCallbackNoop_Metropolis  2 instructions
 * contract : deferred callback arguments ignored -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void teamDamageObjectiveDeferredCallbackNoop_Metropolis(void) { }
