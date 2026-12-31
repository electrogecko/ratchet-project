// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

struct Manipulator;

extern unsigned char *D_002485E0;
extern int D_002485F0, D_002485F4, D_002412AC;
extern void mobyFreePVars_Metropolis(void *data);
extern void mobyDetachManipulator_Metropolis(unsigned char *moby, struct Manipulator *manip);
extern void mobySetGridBounds_Metropolis(void *moby, unsigned bounds);

void vaMobyDeleteFunc_Metropolis(unsigned char *moby)
{
    int data;

    if ((unsigned)moby < (unsigned)D_002485E0) {
        moby[32] = 253;
    } else {
        moby[32] = 254;

        /* Only free private data inside the pool of 64-byte blocks. */
        data = *(int *)(moby + 104);
        if (data && data >= D_002485F0 && data < D_002485F0 + D_002485F4 * 64) {
            mobyFreePVars_Metropolis((void *)data);
            *(int *)(moby + 104) = 0;
        }

        while (*(struct Manipulator **)(moby + 84))
            mobyDetachManipulator_Metropolis(moby, *(struct Manipulator **)(moby + 84));
    }

    *(int *)(moby + 160) = D_002412AC + 2;
    mobySetGridBounds_Metropolis(moby, 0x80807F7F);
}
