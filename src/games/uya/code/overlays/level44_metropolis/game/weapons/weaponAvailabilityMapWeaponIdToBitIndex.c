/* shelf-compile-profile: opt_stack */

/* Weapons Subsystem: Weapon Availability Bitmask Mapping
 *
 * Maps weapon ID (1..10) to bit index (0..8) and inverse.
 */

int weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(int weaponId)
{
    int bit = -1;

    switch (weaponId) {
    case 3:  bit = 0; break;
    case 1:  bit = 1; break;
    case 2:  bit = 2; break;
    case 4:  bit = 3; break;
    case 5:  bit = 4; break;
    case 6:  bit = 5; break;
    case 9:  bit = 6; break;
    case 7:  bit = 7; break;
    case 10: bit = 8; break;
    }
    return bit;
}

int weaponAvailabilityMapBitIndexToWeaponId_Metropolis(int bitIndex)
{
    int id = -1;

    switch (bitIndex) {
    case 0: id = 3;  break;
    case 1: id = 1;  break;
    case 2: id = 2;  break;
    case 3: id = 4;  break;
    case 4: id = 5;  break;
    case 5: id = 6;  break;
    case 6: id = 9;  break;
    case 7: id = 7;  break;
    case 8: id = 10; break;
    }
    return id;
}
