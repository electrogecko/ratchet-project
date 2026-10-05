/* shelf-compile-profile: opt_stack */

/* Weapons Subsystem: Weapon ID to Held OClass Map
 *
 * Maps weapon ID to its held moby class via a dense jump-table switch.
 */

int weaponPickupMapWeaponIdToHeldOClass_Metropolis(int weaponId)
{
    switch (weaponId) {
    case 3: return 0x1096;
    case 2: return 0x1087;
    case 4: return 0x1089;
    case 5: return 0x108A;
    case 6: return 0x1098;
    case 9: return 0x10A7;
    case 7: return 0x10A4;
    }
    return -1;
}
