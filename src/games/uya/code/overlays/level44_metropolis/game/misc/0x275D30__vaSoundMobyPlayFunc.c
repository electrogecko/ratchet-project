// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
extern char D_001FE1A0[];
extern int vaSoundPlayFunc_Metropolis(void *sound, int a1, void *moby, int a3, int a4);

int vaSoundMobyPlayFunc_Metropolis(int soundIdx, int a1, char *moby)
{
    char *pclass;
    char *sounds;
    int handle;
    if (moby == 0)
    {
        return -1;
    }
    pclass = *(char **)(moby + 0x24);
    if (pclass == 0)
    {
        return -1;
    }
    sounds = *(char **)(pclass + 0x28);
    if (sounds == 0)
    {
        return -1;
    }
    if (soundIdx >= *(unsigned char *)(pclass + 0xD))
    {
        return -1;
    }
    handle = vaSoundPlayFunc_Metropolis(sounds + (soundIdx << 5), a1, moby, 0, 0x400);
    if (handle >= 0)
    {
        char *slot = D_001FE1A0 + (handle << 7);
        *(char **)(slot + 0xDC) = moby;
        *(short *)(slot + 0xCA) = soundIdx;
        *(int *)(slot + 0x108) = -1;
    }
    return handle;
}
