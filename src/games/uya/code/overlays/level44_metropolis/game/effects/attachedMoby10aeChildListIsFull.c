/* shelf-compile-profile: opt_stack_nosplit */
extern int D_002498A8[16];
int attachedMoby10aeChildListIsFull_Metropolis(void) {
    int i;
    for (i = 0; i < 16; i++) {
        if (D_002498A8[i] == 0) {
            return 0;
        }
    }
    return 1;
}
