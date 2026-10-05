/* shelf-compile-profile: opt_stack */
/* Subsystem: weapons | Shelf: weaponPickupMapOClassToWeaponId */

/* Weapon-pickup identity: oclass maps, class assignment and enable gates
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(int weaponId);

extern unsigned char g_mobyMClassByOClass[];  /* mobyMClassByOClass_Metropolis */
extern void *g_mobyClassByMClass[];           /* mobyClassByMClass_Metropolis */
extern unsigned char *g_matchSetup;           /* *(void **)0x2417c0 */
extern int g_pickupStateA;                    /* %gp_rel -2208 */
extern int g_pickupStateB;                    /* %gp_rel -2200 */

#define MOBY_OCLASS   0x00AA   /* signed halfword */
#define MOBY_MCLASS   0x00AC
#define MOBY_PCLASS   0x00B0
#define MOBY_PVAR     0x0068
#define PVAR_MODE     0x008C
#define SETUP_MODE    0x0180

#define GUBER_EVENT_PICKUP_INIT 0x04027571
#define GUBER_EVENT_PICKUP_TAKE 0x04027572

/* weaponPickupIsStandardWeaponPickupOClass  14 instructions
 * contract : (unsigned char *moby) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## 0x1abf IS A HOLE INSIDE THE RANGE, AND IT IS A REAL PICKUP
 *
 * The accepted set is `[0x1aba, 0x1abe]` plus `[0x1ac0, 0x1ac1]`. The single excluded
 * oclass, `0x1abf`, is *not* an unused id -- `weaponPickupMapOClassToWeaponId` in this same
 * file maps it to weapon 12. So the predicate does not mean "is a pickup"; it means "is one
 * of the eight standard weapon pickups", and 0x1abf is a pickup that is deliberately not
 * standard.
 *
 * ## Four `slti`s, no `sgt`
 *
 * The last test is `slti $3, 0x1ac0` -- `< 0x1ac0` -- rather than a greater-than against
 * 0x1abf. Arithmetically identical, but the emitted form uses `<` four times, so the source
 * was written as a chain of upper bounds.
 */

/* weaponPickupMapOClassToWeaponId  30 instructions
 * contract : (int oClass) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT IS NOT THE INVERSE OF THE MAP ABOVE -- IT HAS THREE EXTRA CASES
 *
 * The seven pickup oclasses round-trip, but this map also accepts `0x1abf` and `0x1b0a`
 * (both -> weapon 12) and `0x1b09` (-> weapon 15). Two oclasses share one weapon id, which
 * no forward map can express, and neither 12 nor 15 has a pickup oclass to map back to.
 *
 * That is the same 0x1abf that `weaponPickupIsStandardWeaponPickupOClass` excludes.
 */
int weaponPickupMapOClassToWeaponId_Metropolis(int oClass)
{
    int id = -1;

    switch (oClass) {
    case 0x1ABA: id = 5;  break;
    case 0x1ABB: id = 4;  break;
    case 0x1ABC: id = 3;  break;
    case 0x1ABD: id = 2;  break;
    case 0x1ABE: id = 7;  break;
    case 0x1ABF:
    case 0x1B0A: id = 12; break;
    case 0x1AC0: id = 9;  break;
    case 0x1AC1: id = 6;  break;
    case 0x1B09: id = 15; break;
    }
    return id;
}