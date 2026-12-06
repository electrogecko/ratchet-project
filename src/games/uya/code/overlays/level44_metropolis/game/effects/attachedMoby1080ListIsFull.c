/* shelf-compile-profile: opt_stack_nosplit */
extern int D_002496C0[16];
int attachedMoby1080ListIsFull_Metropolis(void) {
    int i;
    for (i = 0; i < 16; i++) {
        if (D_002496C0[i] == 0) {
            return 0;
        }
    }
    return 1;
}
