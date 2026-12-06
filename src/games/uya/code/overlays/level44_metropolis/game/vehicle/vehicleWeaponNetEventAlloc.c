/* shelf-compile-profile: shared */
extern void *D_001DDD6C;

void *vehicleWeaponNetEventAlloc_Metropolis(void) {
    unsigned char *cur = *(unsigned char **)0x2495F8;
    if (cur != 0) {
        unsigned char *next = *(unsigned char **)(cur + 0x24);
        if (next != 0) {
            unsigned char *head;
            *(unsigned char **)0x2495F8 = next;
            head = *(unsigned char **)0x2495FC;
            *(int *)(next + 0x20) = 0;
            *(int *)(cur + 0x20) = 0;
            *(unsigned char **)(cur + 0x24) = head;
            if (head != 0) {
                *(unsigned char **)(head + 0x20) = cur;
            }
            D_001DDD6C = cur;
            return cur;
        }
    }
    return 0;
}
