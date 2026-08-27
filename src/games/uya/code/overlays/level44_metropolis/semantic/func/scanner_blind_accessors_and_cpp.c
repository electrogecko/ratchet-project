/* Scanner-blind scalar/object leaves (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

#define SB_U16(base, offset) (*(unsigned short *)((unsigned char *)(base) + (offset)))
#define SB_U32(base, offset) (*(unsigned int *)((unsigned char *)(base) + (offset)))
#define SB_PTR(base, offset) (*(void **)((unsigned char *)(base) + (offset)))

/* aimPoseInvalidateCachedAngles_Metropolis  4 instructions
 * contract : (pose) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void aimPoseInvalidateCachedAngles_Metropolis(void *pose)
{
    SB_U16(pose, 0xE0) &= 0xFFFDu;
}

/* easeSquare_Metropolis  2 instructions
 * contract : (value) -> value squared
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
float easeSquare_Metropolis(float value) { return value * value; }

/* mobyAttitudeGetController_Metropolis  3 instructions
 * contract : (moby) -> moby->pVar+0x1c controller
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void *mobyAttitudeGetController_Metropolis(Moby *moby)
{
    return SB_PTR(moby->pVar, 0x1C);
}

/* mobyFunctionsClearStateBlockReturnMinusOne_Metropolis  4 instructions
 * contract : (moby, ptrOut, sizeOut) -> -1
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int mobyFunctionsClearStateBlockReturnMinusOne_Metropolis(
    Moby *moby, int *ptrOut, int *sizeOut)
{
    (void)moby;
    *ptrOut = 0;
    *sizeOut = 0;
    return -1;
}

/* cppOperatorDeleteNoop_Metropolis  2 instructions
 * contract : (object) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void cppOperatorDeleteNoop_Metropolis(void *object) { (void)object; }

/* cppPlacementNewReturnBlock_Metropolis  2 instructions
 * contract : (size, block) -> block
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void *cppPlacementNewReturnBlock_Metropolis(unsigned int size, void *block)
{
    (void)size;
    return block;
}

/* weaponClassSwitchFallbackNoop_Metropolis  2 instructions
 * contract : (classId) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void weaponClassSwitchFallbackNoop_Metropolis(int classId) { (void)classId; }

/* weaponClassSwitchAllowedAlwaysTrue_Metropolis  2 instructions
 * contract : (classId) -> true
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int weaponClassSwitchAllowedAlwaysTrue_Metropolis(int classId)
{
    (void)classId;
    return 1;
}

/* collisionVuPathTailNoop_Metropolis  2 instructions
 * contract : callback arguments ignored -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Despite its name, this leaf itself is only jr/nop; no VU state crosses its ABI.
 */
void collisionVuPathTailNoop_Metropolis(void) { }
