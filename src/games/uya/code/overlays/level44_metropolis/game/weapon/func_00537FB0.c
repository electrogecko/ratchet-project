// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

/* Mark all ten weapon event slots inactive and clear the pending count. */
void func_00537FB0(unsigned char *state, int value)
{
    int i;
    int inactive = 255;

    *(int *)(state + 0x368) = value;
    for (i = 9; i >= 0; i--) {
        state[0x42 + i * 0x50] = inactive;
    }
    *(short *)(state + 0x36C) = 0;
}
