/* Scanner-blind guber leaves (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

#define SB_I32(base, offset) (*(int *)((unsigned char *)(base) + (offset)))

/* guberMobyAttachToMoby_Metropolis  2 instructions
 * contract : (object, moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void guberMobyAttachToMoby_Metropolis(void *object, Moby *moby)
{
    *(void **)((unsigned char *)moby + 0x90) = object;
}

/* guberCallbackNoop_Metropolis  2 instructions
 * contract : callback arguments ignored -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void guberCallbackNoop_Metropolis(void) { }

/* guberCallbackReturnZero_Metropolis  2 instructions
 * contract : callback arguments ignored -> zero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int guberCallbackReturnZero_Metropolis(void) { return 0; }

/* guberCallbackObjectField18Equals_Metropolis  4 instructions
 * contract : (object, value) -> object[+0x18] == value
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int guberCallbackObjectField18Equals_Metropolis(void *object, int value)
{
    return SB_I32(object, 0x18) == value;
}

/* guberMasterCallbackNoop_Metropolis  2 instructions
 * contract : callback arguments ignored -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void guberMasterCallbackNoop_Metropolis(void) { }

/* guberObjectGetField18_Metropolis  2 instructions
 * contract : (object) -> object[+0x18]
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int guberObjectGetField18_Metropolis(void *object)
{
    return SB_I32(object, 0x18);
}

/* guberObjectField28Equals_Metropolis  4 instructions
 * contract : (object, value) -> object[+0x28] == value
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int guberObjectField28Equals_Metropolis(void *object, int value)
{
    return SB_I32(object, 0x28) == value;
}

/* guberCallbackNoop2_Metropolis  2 instructions
 * contract : callback arguments ignored -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void guberCallbackNoop2_Metropolis(void) { }

/* guberCallbackNoop3_Metropolis  2 instructions
 * contract : callback arguments ignored -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void guberCallbackNoop3_Metropolis(void) { }
