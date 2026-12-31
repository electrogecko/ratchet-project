// shelf-compile-profile: g8_opt_stack_eeas_loop6_keep_g8

int mobyGetLinkedTransformState_Metropolis(char *moby)
{
    int *state;

    if (!moby) {
empty:
        return 0;
    }
    if (!(*(unsigned short *)(moby + 0x34) & 0x20)) goto empty;
    state = *(int **)(moby + 0x68);
    if (!state) goto empty;
    return state[2];
}
