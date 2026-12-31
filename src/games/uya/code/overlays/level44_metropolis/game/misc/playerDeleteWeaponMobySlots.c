// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int mobyHasOClass18ab_Metropolis(char *, void *);
extern void mobyVisualCloneDeleteSlots_Metropolis(char *);
extern void vaMobyDeleteFunc_Metropolis(void *);

void playerDeleteWeaponMobySlots_Metropolis(char *player)
{
    int i;
    for (i = 0; i < 6; i++)
    {
        if (*(void **)(player + i * 0x50 + 0x450) != 0)
        {
            if (mobyHasOClass18ab_Metropolis(player, *(void **)(player + i * 0x50 + 0x450)) != 0)
            {
                *(unsigned char *)(player + i * 0x50 + 0x46A) = 0;
                mobyVisualCloneDeleteSlots_Metropolis(player + 0x1780);
            }
            vaMobyDeleteFunc_Metropolis(*(void **)(player + i * 0x50 + 0x450));
            *(void **)(player + i * 0x50 + 0x450) = 0;
        }
        if (*(void **)(player + i * 0x50 + 0x454) != 0)
        {
            vaMobyDeleteFunc_Metropolis(*(void **)(player + i * 0x50 + 0x454));
            *(void **)(player + i * 0x50 + 0x454) = 0;
        }
    }
}
