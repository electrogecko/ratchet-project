/* shelf-compile-profile: opt_stack */
extern void *D_00261028[256];

void mobyUnregisterTrackedSlotMoby_Metropolis(void *m)
{
    int i;

    for (i = 0; i < 256; i++) {
        if (D_00261028[i] == m) {
            D_00261028[i] = 0;
            break;
        }
    }
}
