/* shelf-compile-profile: g8_opt_stack */
struct AmmoCfg {
    int oclass;
    int pad[5];
};
extern struct AmmoCfg D_003981E0[];
struct AmmoCfg *ammoPickupFindConfigByOClass_Metropolis(int oclass) {
    struct AmmoCfg *res = 0;
    int i;
    for (i = 0; D_003981E0[i].oclass != -1; i++) {
        if (D_003981E0[i].oclass == oclass) {
            res = &D_003981E0[i];
            break;
        }
    }
    return res;
}
