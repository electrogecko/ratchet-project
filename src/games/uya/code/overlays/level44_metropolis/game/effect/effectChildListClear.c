// shelf-compile-profile: g64_opt_stack_eeas_loop6_g64

extern void *D_00249710[16];

void effectChildListClear_Metropolis(void)
{
    int i;
    for (i = 15; i >= 0; --i) {
        D_00249710[i] = 0;
    }
}
