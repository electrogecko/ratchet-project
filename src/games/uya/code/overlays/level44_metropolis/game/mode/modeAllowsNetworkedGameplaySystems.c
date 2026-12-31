// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DE1C8

/* GP + 0x1918 at runtime. Zero is unchecked, -1 is denied. */
extern short D_001DE1C8;
extern int D_0024145C;
extern int mobyHasFunctionMapForOClass_Metropolis(int oclass);

int modeAllowsNetworkedGameplaySystems_Metropolis(void)
{
    if (!D_001DE1C8) {
        int mode = D_0024145C;
        register int result __asm__("$3");

        if (mode == 6666 || mode == -1 || mode == 39 ||
            mobyHasFunctionMapForOClass_Metropolis(4202))
            result = 1;
        else
            result = -1;
        D_001DE1C8 = result;
    }
    return D_001DE1C8 == 1;
}
