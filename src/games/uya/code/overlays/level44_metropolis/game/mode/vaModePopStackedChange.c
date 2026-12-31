// shelf-compile-profile: g8_opt_stack_nosplit_ps2eeas
// shelf-hoist-only: D_001D7CD0 D_001D7CD4 D_001D7CD8 D_001D7CDC

extern int g_modeOverlayCurrentStreamState_Metropolis;
/* Request payload, depth and completion pointer shared with vaModeRequestChange. */
extern int D_001D7CD0, D_001D7CD4, D_001D7CD8;
extern unsigned char *D_001D7CDC;
extern int D_002487B0[8];

int vaModePopStackedChange_Metropolis(int value, int flags)
{
    register int arg __asm__("$8") = value;
    int status = 0;

    if (g_modeOverlayCurrentStreamState_Metropolis != -2)
        status = 1;
    if (D_001D7CD8 == 0)
        status = 1;
    if (!status) {
        register int *stack __asm__("$3") = D_002487B0;
        int index = D_001D7CD8 - 1;
        register int *entry __asm__("$2");

        D_001D7CD0 = arg;
        /* Compute the entry address before writing the second request field. */
        __asm__ ("" : "+r"(stack));
        entry = (int *)((unsigned)index * sizeof(int) + (unsigned)stack);
        __asm__ ("" : : "r"(entry) : "memory");

        D_001D7CD4 = flags;
        g_modeOverlayCurrentStreamState_Metropolis = *entry;
        D_001D7CD8 = index;
        D_001D7CDC = 0;
    }
    return status;
}
