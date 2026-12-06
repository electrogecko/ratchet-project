/* shelf-compile-profile: shared */

extern int D_001DBF40;
extern int D_001DBF48;

void *oClass1981ResolveLinkedStateField_Metropolis(void *obj, int field, int *outSize) {
    void *ret = 0;
    switch (field) {
        case 0x04027571:
            *outSize = 4;
            ret = &D_001DBF40;
            break;
        case 0x04027572:
            *outSize = 4;
            ret = &D_001DBF48;
            break;
    }
    return ret;
}
