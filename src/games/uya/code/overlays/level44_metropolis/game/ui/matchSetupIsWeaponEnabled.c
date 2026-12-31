// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern unsigned char *D_002417C0;
extern int weaponAvailabilityMapSetupWeaponIdToBitIndex_Metropolis(int);

int matchSetupIsWeaponEnabled_Metropolis(int weapon)
{
    int mask, result = 1;
    if (D_002417C0) {
        mask = D_002417C0[0x199];
        result = (mask >> weaponAvailabilityMapSetupWeaponIdToBitIndex_Metropolis(weapon)) & 1;
    }
    return result;
}
