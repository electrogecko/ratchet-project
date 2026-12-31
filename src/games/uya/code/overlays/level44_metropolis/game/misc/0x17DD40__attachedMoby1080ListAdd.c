// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern void *D_002496C0[2];
extern int D_00249700;
extern int attachedMoby1080ListIsFull_Metropolis(void);
extern int randomIntMod_Metropolis(int);
extern void attachedMobyResolveAndDeleteOClass1080_Metropolis(void *, int, int);
extern void attachedMoby1080ListRemove_Metropolis(void *);

void attachedMoby1080ListAdd_Metropolis(void *moby)
{
    if (attachedMoby1080ListIsFull_Metropolis() == 0)
    {
        int i;
        for (i = 0; i < 16; i++)
        {
            if (D_002496C0[i] == 0)
            {
                D_002496C0[i] = moby;
                return;
            }
        }
    }
    else
    {
        int idx = randomIntMod_Metropolis(16);
        attachedMobyResolveAndDeleteOClass1080_Metropolis(D_002496C0[idx], 0, 0);
        attachedMoby1080ListRemove_Metropolis(D_002496C0[idx]);
        D_002496C0[idx] = moby;
    }
    D_00249700++;
}
