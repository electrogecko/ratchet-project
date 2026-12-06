/* shelf-compile-profile: g8_opt_stack */
struct FnMap {
    int oclass;
    int pad[2];
};
extern struct FnMap D_003BB100[];
int mobyHasFunctionMapForOClass_Metropolis(int oclass) {
    int i;
    for (i = 0; D_003BB100[i].oclass != -1; i++) {
        if (D_003BB100[i].oclass == oclass) return 1;
    }
    return 0;
}
