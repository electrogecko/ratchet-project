// shelf-compile-profile: g32_opt_stack_noczd_eeas_loop6_g32
// shelf-hoist-only: D_001D5F30

typedef unsigned char u8;
extern u8 *D_002494A0[8];
extern u8 *D_001D5F30;
extern float vecDistanceSquared_Metropolis(const void *, const void *);
extern u8 *guberEventCreateForMoby_Metropolis(void *, int, int, int);
extern int weaponPickupIsRandomWeaponPickupOClass_Metropolis(void *);
extern int weaponAvailabilityCountEnabled_Metropolis(void);
extern int weaponAvailabilityIsWeaponEnabled_Metropolis(int);
extern int func_19D650(void);
extern int weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(int);
extern int weaponAvailabilityMapBitIndexToWeaponId_Metropolis(int);
extern void guberEventWriteBytes_Metropolis(u8 *, void *, int);

void weaponPickupQueueInitEvent_Metropolis(u8 *moby, u8 *player)
{
    int delay = 0;
    int i;
    u8 *event;
    u8 id;

    if (player && vecDistanceSquared_Metropolis(player + 160, moby + 16) < 4.0f) {
        for (i = 0; i < 8; ++i) {
            u8 *other = D_002494A0[i];
            if (other && other != player && vecDistanceSquared_Metropolis(player + 160, other + 160) < 20.0f) {
                delay = 250;
                break;
            }
        }
    } else {
        delay = 250;
    }

    event = guberEventCreateForMoby_Metropolis(moby, 0, 0, delay);
    if (weaponPickupIsRandomWeaponPickupOClass_Metropolis(moby)) {
        /* Exclude weapon 1 from both the count and the bit scan. */
        int mask = D_001D5F30[409];
        int choice = 0;
        int count = weaponAvailabilityCountEnabled_Metropolis();
        int skip, i;
        if (weaponAvailabilityIsWeaponEnabled_Metropolis(1))
            --count;
        if (count > 1)
            choice = func_19D650() % count;
        skip = weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(1);
        for (i = 0; i < 8; ++i)
            if (i != skip && ((mask >> i) & 1)) {
                if (!choice) break;
                --choice;
            }
        id = weaponAvailabilityMapBitIndexToWeaponId_Metropolis(i);
        guberEventWriteBytes_Metropolis(event, &id, 1);
    }
}
