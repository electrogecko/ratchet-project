/* shelf-compile-profile: opt_stack_nosplit */
extern int D_002498A8[16];
void attachedMoby10aeChildListRemove_Metropolis(int a0) {
    int i;
    for (i = 0; i < 16; i++) {
        if (D_002498A8[i] == a0) {
            D_002498A8[i] = 0;
            return;
        }
    }
}
