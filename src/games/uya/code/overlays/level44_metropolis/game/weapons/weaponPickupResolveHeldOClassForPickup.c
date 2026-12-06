/* shelf-compile-profile: g8_opt_stack */
#include "uya_overlay_types.h"

typedef unsigned char u8;

typedef struct {
    u8 pad0[128];
    int unk80;
} WeaponPickupPVar;

typedef struct {
    u8 pad0[104];
    WeaponPickupPVar *pVar;
    u8 pad6c[170 - 108];
    short oclass;
} WeaponPickupMoby;

extern int weaponPickupMapWeaponIdToHeldOClass_Metropolis(int);

int weaponPickupResolveHeldOClassForPickup_Metropolis(WeaponPickupMoby *m) {
    WeaponPickupPVar *p = m->pVar;
    switch (m->oclass) {
    case 6842:
        return 4234;
    case 6843:
        return 4233;
    case 6844:
        return 4246;
    case 6845:
        return 4231;
    case 6846:
        return 4260;
    case 6847:
        return 4261;
    case 6848:
        return 4263;
    case 6849:
        return 4248;
    case 6898:
        return 6899;
    case 6921:
        return 6924;
    case 6922:
        return 6925;
    case 6923:
        return 6926;
    case 7966:
        return weaponPickupMapWeaponIdToHeldOClass_Metropolis(p->unk80);
    default:
        return -1;
    }
}
