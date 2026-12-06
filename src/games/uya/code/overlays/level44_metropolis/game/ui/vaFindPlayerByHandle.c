/* shelf-compile-profile: opt_stack_nosplit */
typedef struct {
    int f0;
} Player;
extern Player* D_002494A0[8];
Player* vaFindPlayerByHandle_Metropolis(int a0) {
    int i;
    for (i = 0; i < 8; i++) {
        Player* p = D_002494A0[i];
        if (p != 0 && p->f0 == a0) {
            return p;
        }
    }
    return 0;
}
