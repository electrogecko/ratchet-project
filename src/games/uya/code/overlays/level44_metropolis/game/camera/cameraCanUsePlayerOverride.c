// shelf-compile-profile: g16_opt_stack_ps2eeas_g16
// shelf-hoist-only: g_1dc560_2

extern int g_1dc560_2[4];
extern unsigned char D_24A040[];

int cameraCanUsePlayerOverride_Metropolis(int player)
{
    int allow = 0;

    if (g_1dc560_2[player])
        goto enabled;
    {
        unsigned char *camera = D_24A040 + player * 0x460;
        register int mode __asm__("$4") = *(int *)(camera + 0x50);
        mode = *(short *)((unsigned)mode + 0x86);

        __asm__ ("" : "+r"(mode));
        if (!mode)
            goto check;
        if (mode != 32) {
            allow = 1;
            goto done;
        }
        /* Keep the second mode check and its annulling branch. */
        __asm__ ("" : "+r"(mode));
        if (mode && mode != 32)
            goto done;
check:
        if (*(int *)(camera + 0x454) >= 5)
            goto done;
    }
enabled:
    allow = 1;
done:
    return allow;
}
