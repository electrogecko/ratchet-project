/* shelf-compile-profile: g8_ps2eeas */

/* Weapon-pickup identity: oclass maps, class assignment and enable gates
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(int weaponId);


extern unsigned char g_mobyMClassByOClass[];
  /* mobyMClassByOClass_Metropolis */
extern void *g_mobyClassByMClass[];
           /* mobyClassByMClass_Metropolis */
extern unsigned char *g_matchSetup;
           /* *(void **)0x2417c0 */
extern int g_pickupStateA;
                    /* %gp_rel -2208 */
extern int g_pickupStateB;


/* weaponPickupMapWeaponIdToPickupOClass  26 instructions
 * contract : (int weaponId) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The oclass of the pickup lying on the ground. Ids 2..5 map *descending* (0x1abd down to
 * 0x1aba) while 6, 7 and 9 map to 0x1ac1, 0x1abe and 0x1ac0. So the pickup ids were laid
 * out in reverse of the weapon ids for the first four and then extended forwards -- another
 * table that has to be maintained by hand alongside its inverse below.
 */
int weaponPickupMapWeaponIdToPickupOClass_Metropolis(int weaponId)
{
    switch (weaponId) {
    case 3: return 0x1ABC;
    case 2: return 0x1ABD;
    case 4: return 0x1ABB;
    case 5: return 0x1ABA;
    case 6: return 0x1AC1;
    case 9: return 0x1AC0;
    case 7: return 0x1ABE;
    }
    return -1;
}