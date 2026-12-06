/* shelf-compile-profile: opt_stack_nosplit */
extern int D_00249860[16];
int attachedMoby10adListIsFull_Metropolis(void) {
    int i;
    for (i = 0; i < 16; i++) {
        if (D_00249860[i] == 0) {
            return 0;
        }
    }
    return 1;
}
