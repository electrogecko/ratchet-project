/* Scanner-blind player accessors and reset leaves (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

#define SB_U32(base, offset) (*(unsigned int *)((unsigned char *)(base) + (offset)))
#define SB_PTR(base, offset) (*(void **)((unsigned char *)(base) + (offset)))

/* playerLocalFramePreVisualUpdateNoop_Metropolis  2 instructions
 * contract : (player) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void playerLocalFramePreVisualUpdateNoop_Metropolis(unsigned char *p) { (void)p; }

/* playerClearPendingAnimFrameWindow_Metropolis  4 instructions
 * contract : (player) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void playerClearPendingAnimFrameWindow_Metropolis(unsigned char *p)
{
    SB_U32(p, 0x638) = 0;
    SB_U32(p, 0x630) = (unsigned int)-1;
}

/* playerClearMovementAssistScalars_Metropolis  3 instructions
 * contract : (player) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Ghidra dropped the live a0 argument at the existing caller.
 */
void playerClearMovementAssistScalars_Metropolis(unsigned char *p)
{
    SB_U32(p, 0xFB4) = 0;
    SB_U32(p, 0xFB0) = 0;
}

/* playerResolveRequestedAnimSeqId_Metropolis  2 instructions
 * contract : (player, requestedSequence) -> requestedSequence
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int playerResolveRequestedAnimSeqId_Metropolis(
    unsigned char *p, int requestedSequence)
{
    (void)p;
    return requestedSequence;
}

/* playerGetMoby_Metropolis  2 instructions
 * contract : (player) -> player moby at +0x2524
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
Moby *playerGetMoby_Metropolis(unsigned char *p)
{
    return (Moby *)SB_PTR(p, 0x2524);
}

/* playerGetVehicleMobyNone_Metropolis  2 instructions
 * contract : (player) -> null
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
Moby *playerGetVehicleMobyNone_Metropolis(unsigned char *p) { (void)p; return 0; }

/* playerAllowRemoteLedgeGrabLocal_Metropolis  2 instructions
 * contract : callback arguments ignored -> true
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int playerAllowRemoteLedgeGrabLocal_Metropolis(void) { return 1; }

/* playerAllowRemoteDeathLocal_Metropolis  2 instructions
 * contract : callback arguments ignored -> true
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int playerAllowRemoteDeathLocal_Metropolis(void) { return 1; }

/* playerIsLookCameraDisabledRemote_Metropolis  2 instructions
 * contract : callback arguments ignored -> false
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int playerIsLookCameraDisabledRemote_Metropolis(void) { return 0; }
