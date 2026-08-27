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
int weaponPickupIsStandardWeaponPickupOClass_Metropolis(unsigned char *moby)
{
    short oClass = *(short *)(moby + MOBY_OCLASS);

    if (oClass < 0x1ABA) {
        return 0;
    }
    if (oClass < 0x1ABF) {
        return 1;
    }
    if (!(oClass < 0x1AC2)) {
        return 0;
    }
    if (oClass < 0x1AC0) {
        return 0;
    }
    return 1;
}

/* weaponPickupSetOClassAndClass  16 instructions
 * contract : (unsigned char *moby, short oClass) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A two-hop table walk: oclass selects an mclass byte, the mclass selects a class pointer.
 * Both tables are indexed without a bounds check, so the caller owns the range.
 */
void weaponPickupSetOClassAndClass_Metropolis(unsigned char *moby, short oClass)
{
    unsigned char mClass;

    *(short *)(moby + MOBY_OCLASS) = oClass;
    mClass = g_mobyMClassByOClass[oClass];
    *(unsigned char *)(moby + MOBY_MCLASS) = mClass;
    *(void **)(moby + MOBY_PCLASS) = g_mobyClassByMClass[mClass];
}

/* weaponPickupResolveStateField  19 instructions
 * contract : (void *moby, int eventId, int *sizeOut) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Maps a guber event id to the network state block it reads or writes.
 *
 * ## The failure return borrows a register from the success path
 *
 * `$3 = 0` is set in the *delay slot of the first `beq`*, i.e. on the path that is about to
 * take the branch to the success case. It is only ever read on the no-match path, where
 * `$2 = $3` returns it. A zero computed on the branch that does not need it.
 *
 * ## `$2 = 4` is materialised twice
 *
 * Once at 0x4177e0 and again at 0x4177e4, on the two arms. The `sw $2, 0($6)` that consumes
 * it is shared. Two literals in the source, not one hoisted assignment.
 *
 * ## Both state blocks are gp-relative, four bytes apart
 *
 * `$28 - 2208` and `$28 - 2200`. The size written out is 4 for both, so the two events
 * share a layout and differ only in which word they touch.
 */
void *weaponPickupResolveStateField_Metropolis(void *moby, int eventId, int *sizeOut)
{
    void *block;

    if (eventId == GUBER_EVENT_PICKUP_INIT) {
        block = &g_pickupStateA;
        *sizeOut = 4;
        return block;
    }
    if (eventId != GUBER_EVENT_PICKUP_TAKE) {
        return 0;
    }
    *sizeOut = 4;
    block = &g_pickupStateB;
    return block;
}

/* weaponPickupMapWeaponIdToHeldOClass  26 instructions
 * contract : (int weaponId) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The oclass of the moby the player *holds*. Ids 2..7 and 9; 1, 8 and 10 have no held moby
 * and return -1. Note the values are not contiguous -- 0x1096 and 0x1098 sit between the
 * 0x1087..0x108a run and the 0x10a4/0x10a7 pair, so this cannot be an index computation.
 */
int weaponPickupMapWeaponIdToHeldOClass_Metropolis(int weaponId)
{
    switch (weaponId) {
    case 2: return 0x1087;
    case 3: return 0x1096;
    case 4: return 0x1089;
    case 5: return 0x108A;
    case 6: return 0x1098;
    case 7: return 0x10A4;
    case 9: return 0x10A7;
    }
    return -1;
}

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
    case 2: return 0x1ABD;
    case 3: return 0x1ABC;
    case 4: return 0x1ABB;
    case 5: return 0x1ABA;
    case 6: return 0x1AC1;
    case 7: return 0x1ABE;
    case 9: return 0x1AC0;
    }
    return -1;
}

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

/* weaponPickupIsEnabledForGameMode  27 instructions
 * contract : (unsigned char *moby) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The pvar's mode field gates the pickup against the match setup: 0 always enabled, and
 * 1/2/3 require setup mode 0/1/2 respectively. An off-by-one between the two enumerations
 * that has to be preserved.
 *
 * ## THE SAME GLOBAL IS READ THREE TIMES IN TWO DIFFERENT ADDRESSING MODES
 *
 * The first two reads are `lui 0x24` + `lw 6080` -- absolute. The third is
 * `lw $2, -27008($28)` -- gp-relative. One global, one field, two encodings in twenty-seven
 * instructions. Rewriting all three the same way changes the emitted bytes.
 *
 * ## The result register is initialised in a delay slot on the always-true path
 *
 * `$7 = 0` sits in the delay slot of `beqz $4` -- the branch taken when the mode is 0,
 * which then falls into `$7 = 1`. So the zero is written and immediately overwritten on the
 * one path that reaches it first.
 */
int weaponPickupIsEnabledForGameMode_Metropolis(unsigned char *moby)
{
    int mode = *(int *)(*(unsigned char **)(moby + MOBY_PVAR) + PVAR_MODE);

    if (mode == 0) {
        return 1;
    }
    if (mode == 1 && *(int *)(g_matchSetup + SETUP_MODE) == 0) {
        return 1;
    }
    if (mode == 2 && *(int *)(g_matchSetup + SETUP_MODE) == 1) {
        return 1;
    }
    if (mode == 3 && *(int *)(g_matchSetup + SETUP_MODE) == 2) {
        return 1;
    }
    return 0;
}

/* weaponPickupGetEnabledWeaponValue  9 instructions
 * contract : (unsigned char *moby) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Composes the two maps: oclass -> weapon id -> availability bit index. Both calls are real
 * `jal`s with a saved `$31`, not a tail call, because the second consumes the first's
 * result. The `lh $4, 170($4)` sits in the first call's delay slot, so the oclass is loaded
 * sign-extended after the argument register has already been aliased.
 */
int weaponPickupGetEnabledWeaponValue_Metropolis(unsigned char *moby)
{
    int weaponId =
        weaponPickupMapOClassToWeaponId_Metropolis(*(short *)(moby + MOBY_OCLASS));

    return weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(weaponId);
}
