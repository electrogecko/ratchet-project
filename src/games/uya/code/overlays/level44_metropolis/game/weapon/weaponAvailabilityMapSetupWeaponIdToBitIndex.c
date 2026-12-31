/* shelf-compile-profile: g8_ps2eeas */

int weaponAvailabilityMapSetupWeaponIdToBitIndex_Metropolis(int weaponId)
{
    int result = -1;
    switch (weaponId) {
    case 3: result = 0; break;
    case 1: result = 1; break;
    case 2: result = 2; break;
    case 4: result = 3; break;
    case 5: result = 4; break;
    case 6: result = 5; break;
    case 9: result = 6; break;
    case 7: result = 7; break;
    case 10: result = 8; break;
    }
    return result;
}
