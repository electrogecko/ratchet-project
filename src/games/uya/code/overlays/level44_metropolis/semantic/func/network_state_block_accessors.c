/* Small moby network-state block accessors
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

static int getNetworkStateBlock(
    Moby *moby, unsigned int offset, int size, void **blockOut, int *sizeOut)
{
    *sizeOut = size;
    *blockOut = (unsigned char *)moby->pVar + offset;
    return 0;
}

/* ammoPickupGetNetworkStateBlock_Metropolis  6 instructions
 * contract : expose the first 12 pvar bytes as replicated state
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : moby, pVar, and both output pointers are trusted
 *
 * ## RETURNS THE AMMO PICKUP'S BASE PVAR STATE BLOCK
 */
int ammoPickupGetNetworkStateBlock_Metropolis(
    Moby *moby, void **blockOut, int *sizeOut)
{
    return getNetworkStateBlock(moby, 0, 12, blockOut, sizeOut);
}

/* teamControlGetNetworkStateBlock_Metropolis  7 instructions
 * contract : expose eight pvar bytes beginning at +0x20
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : moby, pVar, and both output pointers are trusted
 *
 * ## RETURNS THE TEAM CONTROL'S PENDING-VALUE STATE BLOCK
 */
int teamControlGetNetworkStateBlock_Metropolis(
    Moby *moby, void **blockOut, int *sizeOut)
{
    return getNetworkStateBlock(moby, 0x20, 8, blockOut, sizeOut);
}

/* nodeOrTurretGetNetworkStateBlock_Metropolis  7 instructions
 * contract : expose 12 pvar bytes beginning at +0x200
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : moby, pVar, and both output pointers are trusted
 *
 * ## RETURNS THE NODE/TURRET TARGET-STATE BLOCK
 */
int nodeOrTurretGetNetworkStateBlock_Metropolis(
    Moby *moby, void **blockOut, int *sizeOut)
{
    return getNetworkStateBlock(moby, 0x200, 12, blockOut, sizeOut);
}

/* gatlingTurretGetNetworkStateBlock_Metropolis  7 instructions
 * contract : expose 16 pvar bytes beginning at +0x220
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : moby, pVar, and both output pointers are trusted
 *
 * ## RETURNS THE GATLING TURRET TARGET-STATE BLOCK
 */
int gatlingTurretGetNetworkStateBlock_Metropolis(
    Moby *moby, void **blockOut, int *sizeOut)
{
    return getNetworkStateBlock(moby, 0x220, 16, blockOut, sizeOut);
}
