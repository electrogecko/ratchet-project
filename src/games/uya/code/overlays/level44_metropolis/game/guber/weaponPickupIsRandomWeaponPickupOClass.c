#include "uya_overlay_types.h"

int weaponPickupIsRandomWeaponPickupOClass_Metropolis(Moby *moby) {
  return moby->oClass == 0x1f1e;
}

int weaponPickupIsOClass1af2_Metropolis(Moby *moby) {
  return moby->oClass == 0x1af2;
}

int weaponPickupIsOClass1b0b_Metropolis(Moby *moby) {
  return moby->oClass == 0x1b0b;
}
