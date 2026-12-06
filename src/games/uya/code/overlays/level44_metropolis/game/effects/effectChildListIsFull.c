/* shelf-compile-profile: opt_stack_nosplit */
extern int D_00249710[16];
int effectChildListIsFull_Metropolis(void) {
    int i;
    for (i = 0; i < 16; i++) {
        if (D_00249710[i] == 0) {
            return 0;
        }
    }
    return 1;
}
