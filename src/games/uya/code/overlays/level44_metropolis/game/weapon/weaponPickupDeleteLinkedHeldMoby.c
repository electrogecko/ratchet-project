/* shelf-compile-profile: opt_stack */

struct WeaponPickupHeldMoby {
    unsigned char pad[170];
    short oclass;
};

struct WeaponPickupHeldPVar {
    unsigned char pad[120];
    struct WeaponPickupHeldMoby *held;
};

struct WeaponPickupHeldObj {
    unsigned char pad[104];
    struct WeaponPickupHeldPVar *pvar;
};

extern int weaponPickupHasFixedWeaponId_Metropolis(struct WeaponPickupHeldObj *);
extern int weaponPickupIsOClass1b0b_Metropolis(struct WeaponPickupHeldObj *);
extern int weaponPickupIsRandomWeaponPickupOClass_Metropolis(struct WeaponPickupHeldObj *);
extern void vaMobyDeleteFunc_Metropolis(struct WeaponPickupHeldMoby *);
extern void weaponPickup1af3CleanupOrDelete_Metropolis(struct WeaponPickupHeldMoby *);

void weaponPickupDeleteLinkedHeldMoby_Metropolis(struct WeaponPickupHeldObj *moby)
{
    struct WeaponPickupHeldPVar *pv = moby->pvar;

    if (pv->held != 0)
    {
        if (weaponPickupHasFixedWeaponId_Metropolis(moby) || weaponPickupIsOClass1b0b_Metropolis(moby) || weaponPickupIsRandomWeaponPickupOClass_Metropolis(moby))
        {
            vaMobyDeleteFunc_Metropolis(pv->held);
        }
        else if (pv->held->oclass == 6899)
        {
            weaponPickup1af3CleanupOrDelete_Metropolis(pv->held);
        }
        pv->held = 0;
    }
}
