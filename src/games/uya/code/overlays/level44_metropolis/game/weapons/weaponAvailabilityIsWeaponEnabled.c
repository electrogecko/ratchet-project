/* shelf-compile-profile: opt_stack_nosplit */
extern unsigned char *D_002417C0;
extern int weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(void);

int weaponAvailabilityIsWeaponEnabled_Metropolis(void) {
    unsigned char *p = D_002417C0;
    int res = 1;
    if (p != 0) {
        int mask = p[409];
        res = (mask >> weaponAvailabilityMapWeaponIdToBitIndex_Metropolis()) & 1;
    }
    return res;
}
