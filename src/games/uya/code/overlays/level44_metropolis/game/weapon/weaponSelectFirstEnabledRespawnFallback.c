/* shelf-compile-profile: g8_opt_stack */
struct FallbackTable {
    int vals[8];
};
extern struct FallbackTable D_00246210;
extern int weaponAvailabilityIsWeaponEnabled_Metropolis(int);
int weaponSelectFirstEnabledRespawnFallback_Metropolis(void) {
    struct FallbackTable tbl = D_00246210;
    int i;
    int ret = 10;
    for (i = 0; i < 8; i++) {
        if (weaponAvailabilityIsWeaponEnabled_Metropolis(tbl.vals[i])) {
            ret = tbl.vals[i];
            break;
        }
    }
    return ret;
}
