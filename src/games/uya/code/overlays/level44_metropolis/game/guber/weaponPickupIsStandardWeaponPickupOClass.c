/* shelf-compile-profile: shared */

int weaponPickupIsStandardWeaponPickupOClass_Metropolis(void *moby) {
    short oClass = *(short *)((char *)moby + 0xAA);
    if (oClass < 0x1ABA) goto ret_false;
    if (oClass < 0x1ABF) goto ret_true;
    if (oClass >= 0x1AC2) goto ret_false;
    if (oClass < 0x1AC0) goto ret_false;
ret_true:
    return 1;
ret_false:
    return 0;
}
