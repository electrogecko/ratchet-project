/* shelf-compile-profile: shared */

int playerWeaponSlotHasWeaponId14Or15_Metropolis(void *player, int slot) {
    char *pSlot = (char *)player + slot * 0x50;
    if (*(int *)(pSlot + 0x474) != 2) {
        slot = -1;
    } else {
        slot = *(int *)(pSlot + 0x478);
    }
    return (slot == 14 || slot == 15);
}
