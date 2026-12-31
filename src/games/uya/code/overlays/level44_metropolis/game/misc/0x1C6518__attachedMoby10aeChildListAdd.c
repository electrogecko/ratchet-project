// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern void *D_002498A8[2];
extern int attachedMoby10aeChildListIsFull_Metropolis(void);
extern int randomIntMod_Metropolis(int);
extern void attachedMobyDeleteOClass10aeChildWithBurst_Metropolis(void *);
extern void attachedMoby10aeChildListRemove_Metropolis(void *);

void attachedMoby10aeChildListAdd_Metropolis(void *moby)
{
    if (attachedMoby10aeChildListIsFull_Metropolis() == 0)
    {
        int i;
        for (i = 0; i < 16; i++)
        {
            if (D_002498A8[i] == 0)
            {
                D_002498A8[i] = moby;
                return;
            }
        }
    }
    else
    {
        int idx = randomIntMod_Metropolis(16);
        attachedMobyDeleteOClass10aeChildWithBurst_Metropolis(D_002498A8[idx]);
        attachedMoby10aeChildListRemove_Metropolis(D_002498A8[idx]);
        D_002498A8[idx] = moby;
    }
}
