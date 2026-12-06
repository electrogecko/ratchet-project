/* shelf-compile-profile: opt_stack */
int playerGetEquippedWeaponSlot_Metropolis(const unsigned char *p) {
    if (*((const int *)(p + 0x0474)) == 2) {
        return *((const int *)(p + 0x0478));
    }
    return -1;
}
