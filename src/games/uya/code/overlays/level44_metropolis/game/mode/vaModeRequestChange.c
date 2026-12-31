// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7CD0 D_001D7CD4 D_001D7CD8 D_001D7CDC

extern int g_modeOverlayCurrentStreamState_Metropolis;
extern unsigned char D_00242A78[];
/* GP aliases for the request payload, stack depth and completion flag. */
extern int D_001D7CD0, D_001D7CD4, D_001D7CD8;
extern unsigned char *D_001D7CDC;
extern int D_002487B0[8];
extern int g_modeCurrentGameplayMode_Metropolis;

int vaModeRequestChange_Metropolis(int mode, int push, int arg, int flags, unsigned char *done)
{
    register int pushMode __asm__("$3");
    int status = 0;
    int locked;

    if (done)
        *done = 0;
    pushMode = 1;
    /* Later failures take precedence, including the per-mode lock. */
    if (g_modeOverlayCurrentStreamState_Metropolis != -2)
        status = -1;
    if (push == pushMode && D_001D7CD8 >= 8)
        status = -2;
    locked = 0;
    if (mode >= 0)
        locked = D_00242A78[mode];
    if (locked)
        status = -3;

    if (!status) {
        g_modeOverlayCurrentStreamState_Metropolis = mode;
        D_001D7CD0 = arg;
        D_001D7CD4 = flags;
        D_001D7CDC = done;
        if (push == 1) {
            register int index __asm__("$3") = D_001D7CD8;
            register int *stack __asm__("$4") = D_002487B0;

            stack[index++] = g_modeCurrentGameplayMode_Metropolis;
            D_001D7CD8 = index;
        }
    }
    return status;
}
