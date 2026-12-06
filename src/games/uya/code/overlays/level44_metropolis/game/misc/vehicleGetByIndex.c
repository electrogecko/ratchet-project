/* shelf-compile-profile: shared */

extern int D_001DAAE8;
extern char D_333EC0[];

void *vehicleGetByIndex_Metropolis(int index) {
    void *res = 0;
    if (index < D_001DAAE8) {
        res = (void *)(D_333EC0 + index * 0x340);
    }
    return res;
}
