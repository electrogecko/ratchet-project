/* Scanner-blind gameplay callback leaves (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

/* ammoPickupSkipsWeaponGrant_Metropolis  2 instructions
 * contract : () -> true
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int ammoPickupSkipsWeaponGrant_Metropolis(void *pickup)
{
    (void)pickup;
    return 1;
}

/* ammoPickupGuberUpdateNoOp_Metropolis  2 instructions
 * contract : callback arguments ignored -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void ammoPickupGuberUpdateNoOp_Metropolis(void) { }

/* turboSliderOClassHelperReturnZero_Metropolis  2 instructions
 * contract : callback arguments ignored -> zero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int turboSliderOClassHelperReturnZero_Metropolis(void) { return 0; }

/* oClass0cbeFunctionSlot08NoOp_Metropolis  2 instructions
 * contract : function-map slot -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void oClass0cbeFunctionSlot08NoOp_Metropolis(void) { }

/* hovershipOClassHelperReturnZero_Metropolis  2 instructions
 * contract : callback arguments ignored -> zero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int hovershipOClassHelperReturnZero_Metropolis(void) { return 0; }

/* nodeOrTurretFunctionSlot08Noop_Metropolis  2 instructions
 * contract : function-map slot -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void nodeOrTurretFunctionSlot08Noop_Metropolis(void) { }

/* gatlingTurretDeferredCallbackNoop_Metropolis  2 instructions
 * contract : deferred callback arguments ignored -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void gatlingTurretDeferredCallbackNoop_Metropolis(void) { }

/* gatlingTurretFunctionSlot08Noop_Metropolis  2 instructions
 * contract : function-map slot -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void gatlingTurretFunctionSlot08Noop_Metropolis(void) { }

/* frameNoopCallback_Metropolis  2 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void frameNoopCallback_Metropolis(void) { }
