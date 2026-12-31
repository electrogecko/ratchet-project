// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int chunkUpdate_Metropolis(unsigned char *);
extern float D_002481CC;
extern int randomIntMod_Metropolis(int);
extern void mobySetStateAndRememberPrevious_Metropolis(unsigned char *, int, int);
extern void vaMobyDeleteFunc_Metropolis(unsigned char *);

void chunkMobyUpdate_Metropolis(unsigned char *moby)
{
    switch (moby[0x20])
    {
        case 0:
            if (chunkUpdate_Metropolis(moby) != 0 || (D_002481CC > 0.95f && randomIntMod_Metropolis(10) == 0))
            {
                mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
                *(unsigned short *)(moby + 0x34) |= 0x2800;
            }
            break;
        case 1:
            chunkUpdate_Metropolis(moby);
            if (moby[0x23] < 2)
            {
                vaMobyDeleteFunc_Metropolis(moby);
            }
            else
            {
                moby[0x23] -= 2;
            }
            break;
    }
}
