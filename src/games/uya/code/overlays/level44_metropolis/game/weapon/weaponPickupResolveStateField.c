/* shelf-compile-profile: shared */

extern int D_001DC010;
extern int D_001DC018;

void *weaponPickupResolveStateField_Metropolis(void *obj, int field, int *outSize) {
    void *ret = 0;
    switch (field) {
        case 0x04027571:
            *outSize = 4;
            ret = &D_001DC010;
            break;
        case 0x04027572:
            *outSize = 4;
            ret = &D_001DC018;
            break;
    }
    return ret;
}
