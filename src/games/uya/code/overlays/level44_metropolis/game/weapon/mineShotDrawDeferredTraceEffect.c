// shelf-compile-profile: g8_opt_stack_ps2eeas
// shelf-hoist-only: D_001D5A08

extern unsigned char *vaPlayerStructArray_Metropolis[8];
extern int D_001D5A08;
extern void gfxDrawWorldSpaceLineEffect_Metropolis(float scale, const void *start, const void *direction, const unsigned int *colors, int flags);

void mineShotDrawDeferredTraceEffect_Metropolis(unsigned char *moby)
{
    unsigned char *state, *player;
    unsigned short id;

    if (!moby || moby[32] == 254 || moby[32] == 253)
        return;
    state = *(unsigned char **)(moby + 104);
    if (!state)
        return;

    id = *(unsigned short *)(state + 124);
    player = 0;
    if (id < 8) {
        int index = (short)id;
        register unsigned char **table __asm__("$3") = vaPlayerStructArray_Metropolis;
        player = table[index];
    }

    if (player && player[9417] == D_001D5A08 && !*(short *)(state + 54))
        gfxDrawWorldSpaceLineEffect_Metropolis(1.0f, state + 16, state + 32, 0, 1);
}
