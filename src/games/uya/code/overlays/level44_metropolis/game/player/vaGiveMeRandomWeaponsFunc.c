// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
// shelf-hoist-only: D_001DA9A0

extern int D_001DA9A0[8];
extern int randomIntMod_Metropolis(int);
extern int weaponAvailabilityIsWeaponEnabled_Metropolis(int);
extern void vaGiveWeaponFunc_Metropolis(void *, int, int);
extern void vaEquipWeaponFunc_Metropolis(void *, int);
extern int weaponSelectFirstEnabledRespawnFallback_Metropolis(void *);

void vaGiveMeRandomWeaponsFunc_Metropolis(char *player, int count)
{
    int i;
    int swaps = randomIntMod_Metropolis(4) + 3;
    int given;

    for (i = 0; i < swaps; ++i) {
        int slot, temp = D_001DA9A0[i];

        if (i < 3)
            slot = randomIntMod_Metropolis(5) + 3;
        else
            slot = randomIntMod_Metropolis(8);
        D_001DA9A0[i] = D_001DA9A0[slot];
        D_001DA9A0[slot] = temp;
    }

    given = 0;

    for (i = 0; i < 8; ++i) {
        if (weaponAvailabilityIsWeaponEnabled_Metropolis(D_001DA9A0[i])) {
            vaGiveWeaponFunc_Metropolis(player + 6720, D_001DA9A0[i], 1);
            if (!given || D_001DA9A0[i] == 1)
                vaEquipWeaponFunc_Metropolis(player + 6720, D_001DA9A0[i]);
            ++given;
            if (given == count)
                break;
        }
    }

    if (!given) {
        int fallback = weaponSelectFirstEnabledRespawnFallback_Metropolis(player);
        vaGiveWeaponFunc_Metropolis(player + 6720, fallback, 1);
        vaEquipWeaponFunc_Metropolis(player + 6720, fallback);
    }
}
